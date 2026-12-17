
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

let totalTests = 0;
let passedTests = 0;

function sendRequest(request) {
    return new Promise((resolve, reject) => {
        ws.once("message", (message) => {
            try {
                resolve(JSON.parse(message.toString()));
            } catch (error) {
                reject(error);
            }
        });

        ws.send(JSON.stringify(request), (error) => {
            if (error) reject(error);
        });
    });
}

function formatJson(data, depth = 0) {
    const spaces = " ".repeat(4 * depth);
    const nextSpaces = " ".repeat(4 * (depth + 1));

    if (Array.isArray(data)) {
        return `[${data.map(item =>
            formatJson(item, depth)
        ).join(", ")}]`;
    }

    if (data !== null && typeof data === "object") {
        const entries = Object.entries(data);

        if (entries.length === 0) return "{}";

        return `{\n${entries.map(([key, value]) =>
            `${nextSpaces}${JSON.stringify(key)}: ${formatJson(value, depth + 1)}`
        ).join(",\n")}\n${spaces}}`;
    }

    return JSON.stringify(data);
}

async function runTest(name, makeRequest, validate) {
    totalTests++;

    console.log(`Running test ${totalTests}: ${name}`);

    let request;
    let response;

    try {
        request = makeRequest();

        response = await sendRequest(request);

        validate(response);

        passedTests++;

        console.log(`[PASS] ${name}\n`);

        results.push({
            name,
            request,
            response
        });

        return response;

    } catch (error) {
        console.log(`[FAIL] ${name}`);
        console.log(error.message);
        console.log();

        results.push({
            name,
            ...(request !== undefined ? { request } : {}),
            ...(response !== undefined ? { response } : {}),
            error: error.message
        });

        return null;
    }
}

function checkId(id) {
    assert.ok(
        Number.isInteger(id) && id > 0,
        "Invalid object ID"
    );
}

function checkError(response, errorType) {
    assert.equal(
        response.status,
        `error : ${errorType}`
    );
}

async function runTests() {
    console.log("Connected to Geometry Server!\n");

    // Test 1
    await runTest(
        "Create point but not have active plane",
        () => [2, 0, [2, 3, 0]],
        response => {
            checkError(response, "NoActivePlane");
        }
    );

    // Test 2
    await runTest(
        "Create valid plane",
        () => [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
        response => {
            assert.equal(response.status, "Plane created");

            checkId(response.id);

            assert.deepEqual(response.plane.center, [0, 3, 2]);
            assert.deepEqual(response.plane.x, [0, 1, 0]);
            assert.deepEqual(response.plane.y, [0, 0, 1]);
            assert.deepEqual(response.plane.z, [1, 0, 0]);
            assert.equal(response.plane.length, 20);
        }
    );

    // Test 3
    await runTest(
        "Create point, have active plane but point not on this plane",
        () => [2, 0, [2, 3, 0]],
        response => {
            checkError(response, "PointNotOnPlane");
        }
    );

    // Test 4
    await runTest(
        "Create point without coordinates",
        () => [2, 0],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 5
    await runTest(
        "Create point with invalid number of coordinates",
        () => [2, 0, [1, 2]],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 6
    await runTest(
        "Create point with string coordinates",
        () => [2, 0, ["a", 2, 3]],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 7
    await runTest(
        "Create point with boolean coordinates",
        () => [2, 0, [1, true, 3]],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 8
    const point = await runTest(
        "Create point on plane",
        () => [2, 0, [0, 3, 4]],
        response => {
            assert.equal(response.status, "Point created");

            checkId(response.id);

            assert.deepEqual(
                response.point.point,
                [0, 3, 4]
            );
        }
    );

    // Test 9
    await runTest(
        "Update point",
        () => {
            checkId(point?.id);

            return [2, point.id, [0, 5, 4]];
        },
        response => {
            assert.equal(response.status, "Point updated");

            assert.equal(response.id, point.id);

            assert.deepEqual(
                response.point.point,
                [0, 5, 4]
            );
        }
    );

    // Test 10
    await runTest(
        "Update point outside plane boundary",
        () => {
            checkId(point?.id);

            return [2, point.id, [0, 14, 2]];
        },
        response => {
            checkError(response, "PointNotOnPlane");
        }
    );

    // Test 11
    await runTest(
        "Create point outside plane boundary",
        () => [2, 0, [0, 14, 2]],
        response => {
            checkError(response, "PointNotOnPlane");
        }
    );

    fs.writeFileSync(
        path.join(__dirname, "data.json"),
        formatJson(results)
    );

    console.log("--------------------------------");
    console.log(`Total tests: ${totalTests}`);
    console.log(`Passed: ${passedTests}`);
    console.log(`Failed: ${totalTests - passedTests}`);
    console.log("--------------------------------");

    ws.close();
}

ws.on("open", runTests);

ws.on("error", (error) => {
    console.error("WebSocket error:", error.message);
});
