
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const PLANE = 0;
const CREATE = 0;
const ACTIVATE = -2;
const DEACTIVATE = -3;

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

        validate(response, request);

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

// Check equal values
function checkEqual(actual, expected, field) {
    assert.deepEqual(
        actual,
        expected,
        `\nField:    ${field}` +
        `\nExpected: ${JSON.stringify(expected)}` +
        `\nActual:   ${JSON.stringify(actual)}`
    );
}

// Check different values
function checkNotEqual(actual, unexpected, field) {
    assert.notDeepEqual(
        actual,
        unexpected,
        `\nField:    ${field}` +
        `\nExpected: Different from ${JSON.stringify(unexpected)}` +
        `\nActual:   ${JSON.stringify(actual)}`
    );
}

// Check valid object ID
function checkId(id) {
    assert.ok(
        Number.isInteger(id) && id > 0,
        `\nField:    id` +
        `\nExpected: Positive integer` +
        `\nActual:   ${id}`
    );
}

// Check response error
function checkError(response, errorType) {
    checkEqual(
        response.status,
        `error : ${errorType}`,
        "status"
    );
}

// Check created plane data
function checkPlane(response, request) {
    checkEqual(response.status, "Plane created", "status");

    checkId(response.id);

    checkEqual(response.plane?.center, request[2], "center");
    checkEqual(response.plane?.x, request[3], "xDirection");
    checkEqual(response.plane?.y, request[4], "yDirection");
    checkEqual(response.plane?.z, request[5], "zDirection");
    checkEqual(response.plane?.length, request[6], "length");
}

async function runTests() {
    console.log("Connected to Geometry Server!\n");

    // Test 1
    await runTest(
        "Plane without center",
        () => [PLANE, CREATE, [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 2
    await runTest(
        "Plane without xDirection",
        () => [PLANE, CREATE, [0, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 3
    await runTest(
        "Plane without yDirection",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 4
    await runTest(
        "Plane without zDirection",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 5
    await runTest(
        "Plane without action type",
        () => [null, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 6
    await runTest(
        "Plane without operation",
        () => [PLANE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 7
    await runTest(
        "Plane without length",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1]],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 8
    await runTest(
        "Plane with invalid xDirection coordinate count",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0], [0, 1, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 9
    await runTest(
        "Plane with invalid yDirection coordinate count",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 10
    await runTest(
        "Plane with invalid zDirection coordinate count",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 11
    await runTest(
        "Plane with invalid center coordinate count",
        () => [PLANE, CREATE, [0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 12
    await runTest(
        "Plane with string coordinates",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], ["a", "b", 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 13
    await runTest(
        "Plane with boolean coordinates",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, true, 0], [0, 0, 1], 10],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 14
    await runTest(
        "Plane with string length",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], "foo"],
        response => {
            checkError(response, "InvalidRequestFormat");
        }
    );

    // Test 15
    await runTest(
        "Plane with negative length",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], -10],
        response => {
            checkError(response, "InvalidPlaneParameters");
        }
    );

    // Test 16
    await runTest(
        "Plane with length outside the specified range",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10000],
        response => {
            checkError(response, "InvalidPlaneParameters");
        }
    );

    // Test 17
    const firstPlane = await runTest(
        "Create valid plane",
        () => [PLANE, CREATE, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        (response, request) => {
            checkPlane(response, request);
        }
    );

    // Test 18
    await runTest(
        "Deactivate first plane",
        () => {
            checkId(firstPlane?.id);

            return [PLANE, firstPlane.id, DEACTIVATE];
        },
        response => {
            checkEqual(
                response.status,
                "Plane deactivated",
                "status"
            );
        }
    );

    // Test 19
    const secondPlane = await runTest(
        "Create valid plane with different directions",
        () => [PLANE, CREATE, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
        (response, request) => {
            checkPlane(response, request);

            checkId(firstPlane?.id);

            checkNotEqual(
                response.id,
                firstPlane.id,
                "id"
            );
        }
    );

    // Test 20
    await runTest(
        "Deactivate second plane",
        () => {
            checkId(secondPlane?.id);

            return [PLANE, secondPlane.id, DEACTIVATE];
        },
        response => {
            checkEqual(
                response.status,
                "Plane deactivated",
                "status"
            );
        }
    );

    // Test 21
    await runTest(
        "Deactivate already deactivated plane",
        () => {
            checkId(secondPlane?.id);

            return [PLANE, secondPlane.id, DEACTIVATE];
        },
        response => {
            checkError(response, "NoActivePlane");
        }
    );

    // Test 22
    await runTest(
        "Activate first plane",
        () => {
            checkId(firstPlane?.id);

            return [PLANE, firstPlane.id, ACTIVATE];
        },
        response => {
            checkEqual(
                response.status,
                "Plane activated",
                "status"
            );
        }
    );

    // Test 23
    await runTest(
        "Activate second plane while first plane is active",
        () => {
            checkId(secondPlane?.id);

            return [PLANE, secondPlane.id, ACTIVATE];
        },
        response => {
            checkError(response, "PlaneAlreadyActive");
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

    if (passedTests !== totalTests) {
        process.exitCode = 1;
    }

    ws.close();
}

ws.on("open", runTests);

ws.on("error", (error) => {
    console.error("WebSocket error:", error.message);
    process.exitCode = 1;
});
