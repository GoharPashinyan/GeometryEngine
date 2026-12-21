
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

let pointId;

let passedTests = 0;
let totalTests = 0;

function sendRequest(request) {
    return new Promise((resolve, reject) => {
        ws.once("message", message => {
            try {
                resolve(JSON.parse(message.toString()));
            } catch (error) {
                reject(error);
            }
        });

        ws.send(JSON.stringify(request), error => {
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

function checkEqual(actual, expected, field) {
    assert.deepEqual(
        actual,
        expected,
        `\nField:    ${field}` +
        `\nExpected: ${JSON.stringify(expected)}` +
        `\nActual:   ${JSON.stringify(actual)}`
    );
}

function checkId(id) {
    assert.ok(
        Number.isInteger(id) && id > 0,
        `Invalid ID: ${id}`
    );
}

function checkResponse(response, expected, request) {
    let actualStatus = "unknown";

    if (
        response.status === "error" ||
        (
            typeof response.status === "string" &&
            response.status.startsWith("error : ")
        )
    ) {
        actualStatus = "error";
    }
    else if (
        response.status === "Plane created" ||
        response.status === "Point created" ||
        response.status === "Point updated"
    ) {
        actualStatus = "success";
    }

    checkEqual(actualStatus, expected.status, "status");

    if (actualStatus === "error") {
        assert.ok(
            typeof response.message === "string" &&
            response.message.length > 0,
            "Missing error message"
        );
    }

    if (actualStatus === "success") {
        checkId(response.id);

        // Create Plane
        if (request[0] === 0 && request[1] === 0) {
            checkEqual(response.status, "Plane created", "status");

            checkEqual(response.plane?.center, request[2], "center");
            checkEqual(response.plane?.x, request[3], "x");
            checkEqual(response.plane?.y, request[4], "y");
            checkEqual(response.plane?.z, request[5], "z");
            checkEqual(response.plane?.length, request[6], "length");
        }

        // Create Point
        else if (request[0] === 2 && request[1] === 0) {
            checkEqual(response.status, "Point created", "status");

            checkEqual(
                response.point?.point,
                request[2],
                "point"
            );
        }

        // Update Point
        else if (request[0] === 2 && request[1] > 0) {
            checkEqual(response.status, "Point updated", "status");

            checkEqual(response.id, request[1], "id");

            checkEqual(
                response.point?.point,
                request[2],
                "point"
            );
        }
    }
}

async function runTest(test) {
    totalTests++;

    console.log(`Running test ${totalTests}: ${test.name}`);

    let request;
    let response;

    try {
        request = typeof test.request === "function"
            ? test.request()
            : test.request;

        response = await sendRequest(request);

        checkResponse(response, test.expected, request);

        passedTests++;

        console.log(`[PASS] ${test.name}\n`);

        results.push({
            name: test.name,
            request,
            response
        });

        return response;

    } catch (error) {
        console.log(`[FAIL] ${test.name}`);
        console.log(error.message);
        console.log();

        results.push({
            name: test.name,
            request,
            response,
            error: error.message
        });

        return null;
    }
}

async function runTests() {
    console.log("Connected to Geometry Server!\n");

    const tests = [{
        name: "Create point without active plane",
        request: [2, 0, [2, 3, 0]],
        expected: {status: "error"}
    }, {
        name: "Create valid plane",
        request: [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
        expected: {status: "success"}
    }, {
        name: "Create point not on active plane",
        request: [2, 0, [2, 3, 0]],
        expected: {status: "error"}
    }, {
        name: "Create point without coordinates",
        request: [2, 0],
        expected: {status: "error"}
    }, {
        name: "Create point with invalid number of coordinates",
        request: [2, 0, [1, 2]],
        expected: {status: "error"}
    }, {
        name: "Create point with string coordinates",
        request: [2, 0, ["a", 2, 3]],
        expected: {status: "error"}
    }, {
        name: "Create point with boolean coordinates",
        request: [2, 0, [1, true, 3]],
        expected: {status: "error"}
    }];

    for (const test of tests) {
        await runTest(test);
    }

    // Test 8
    const point = await runTest({
        name: "Create point on plane",
        request: [2, 0, [0, 3, 4]],
        expected: {status: "success"}
    });

    pointId = point?.id;

    // Test 9
    await runTest({
        name: "Update point",
        request: () => {
            checkId(pointId);

            return [2, pointId, [0, 5, 4]];
        },
        expected: {status: "success"}
    });

    // Test 10
    await runTest({
        name: "Update point outside plane boundary",
        request: () => {
            checkId(pointId);

            return [2, pointId, [0, 14, 2]];
        },
        expected: {status: "error"}
    });

    // Test 11
    await runTest({
        name: "Create point outside plane boundary",
        request: [2, 0, [0, 14, 2]],
        expected: {status: "error"}
    });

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

ws.on("error", error => {
    console.error("WebSocket error:", error.message);
    process.exitCode = 1;
});
