
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

let firstPlaneId;
let secondPlaneId;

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
        response.status?.startsWith("error : ")
    ) {
        actualStatus = "error";
    }
    else if (
        response.status === "Plane created" ||
        response.status === "Plane updated" ||
        response.status === "Plane activated" ||
        response.status === "Plane deactivated"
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
        if (request[1] === 0) {
            checkEqual(response.status, "Plane created", "status");
            checkEqual(response.plane?.center, request[2], "center");
            checkEqual(response.plane?.x, request[3], "x");
            checkEqual(response.plane?.y, request[4], "y");
            checkEqual(response.plane?.z, request[5], "z");
            checkEqual(response.plane?.length, request[6], "length");
        }

        // Activate Plane
        else if (request[2] === -2) {
            checkEqual(response.status, "Plane activated", "status");
            checkEqual(response.id, request[1], "id");
        }

        // Deactivate Plane
        else if (request[2] === -3) {
            checkEqual(response.status, "Plane deactivated", "status");
            checkEqual(response.id, request[1], "id");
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
        name: "Plane without center",
        request: [0, 0, [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane without xDirection",
        request: [0, 0, [0, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane without yDirection",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane without zDirection",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], 10],
        expected: {status: "error"}
    }, {
        name: "Plane with invalid action type",
        request: [null, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane without operation",
        request: [0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane without length",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1]],
        expected: {status: "error"}
    }, {
        name: "Plane with invalid xDirection coordinate count",
        request: [0, 0, [0, 0, 0], [1, 0], [0, 1, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane with invalid yDirection coordinate count",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane with invalid zDirection coordinate count",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane with invalid center coordinate count",
        request: [0, 0, [0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane with string coordinates",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], ["a", "b", 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane with boolean coordinates",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, true, 0], [0, 0, 1], 10],
        expected: {status: "error"}
    }, {
        name: "Plane with string length",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], "foo"],
        expected: {status: "error"}
    }, {
        name: "Plane with negative length",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], -10],
        expected: {status: "error"}
    }, {
        name: "Length is outside the specified range",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10000],
        expected: {status: "error"}
    }];

    for (const test of tests) {
        await runTest(test);
    }

    // Test 17
    const firstPlane = await runTest({
        name: "Create valid plane",
        request: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10],
        expected: {status: "success"}
    });

    firstPlaneId = firstPlane?.id;

    // Test 18
    await runTest({
        name: "Deactivate first plane",
        request: () => {
            checkId(firstPlaneId);
            return [0, firstPlaneId, -3];
        },
        expected: {status: "success"}
    });

    // Test 19
    const secondPlane = await runTest({
        name: "Create valid plane with different directions",
        request: [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
        expected: {status: "success"}
    });

    secondPlaneId = secondPlane?.id;

    // Test 20
    await runTest({
        name: "Deactivate second plane",
        request: () => {
            checkId(secondPlaneId);
            return [0, secondPlaneId, -3];
        },
        expected: {status: "success"}
    });

    // Test 21
    await runTest({
        name: "Deactivate already deactivated plane",
        request: () => {
            checkId(secondPlaneId);
            return [0, secondPlaneId, -3];
        },
        expected: {status: "error"}
    });

    // Test 22
    await runTest({
        name: "Activate first plane",
        request: () => {
            checkId(firstPlaneId);
            return [0, firstPlaneId, -2];
        },
        expected: {status: "success"}
    });

    // Test 23
    await runTest({
        name: "Activate second plane while first plane is active",
        request: () => {
            checkId(secondPlaneId);
            return [0, secondPlaneId, -2];
        },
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
