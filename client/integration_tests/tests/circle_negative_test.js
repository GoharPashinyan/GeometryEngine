
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

let planeId;
let circleId;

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
        return `[${data.map(item => formatJson(item, depth)).join(", ")}]`;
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
    } else if (
        response.status === "Plane created" ||
        response.status === "Plane deactivated" ||
        response.status === "Circle created" ||
        response.status === "Circle updated"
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

        // Plane Create
        if (request[0] === 0 && request[1] === 0) {
            checkEqual(response.status, "Plane created", "status");
            checkEqual(response.plane?.center, request[2], "center");
            checkEqual(response.plane?.x, request[3], "x");
            checkEqual(response.plane?.y, request[4], "y");
            checkEqual(response.plane?.z, request[5], "z");
            checkEqual(response.plane?.length, request[6], "length");
        }

        // Plane Deactivate
        else if (request[0] === 0 && request[2] === -3) {
            checkEqual(response.status, "Plane deactivated", "status");
            checkEqual(response.id, request[1], "id");
        }

        // Circle Create
        else if (request[0] === 3 && request[1] === 0) {
            checkEqual(response.status, "Circle created", "status");
            checkEqual(response.circle?.center, request[2], "center");
            checkEqual(response.circle?.radius, request[3], "radius");
            checkEqual(response.circle?.normal, request[4], "normal");
        }

        // Circle Update
        else if (request[0] === 3 && request[1] > 0) {
            checkEqual(response.status, "Circle updated", "status");
            checkEqual(response.id, request[1], "id");
            checkEqual(response.circle?.center, request[2], "center");
            checkEqual(response.circle?.radius, request[3], "radius");
            checkEqual(response.circle?.normal, request[4], "normal");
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

    await runTest({
        name: "Create circle without active plane",
        request: [3, 0, [0, 3, 2], 3, [1, 0, 0]],
        expected: {"status": "error"}
    });

    const plane = await runTest({
        name: "Create valid plane",
        request: [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
        expected: {"status": "success"}
    });

    planeId = plane?.id;

    const tests = [
        {
            name: "Create circle with center not on plane",
            request: [3, 0, [2, 3, 2], 3, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle without center",
            request: [3, 0, 3, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle without radius",
            request: [3, 0, [0, 3, 2], [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle without normal",
            request: [3, 0, [0, 3, 2], 3],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with invalid number of center coordinates",
            request: [3, 0, [0, 3], 3, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with invalid number of normal coordinates",
            request: [3, 0, [0, 3, 2], 3, [1, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with string center coordinates",
            request: [3, 0, ["a", 3, 2], 3, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with boolean center coordinates",
            request: [3, 0, [0, true, 2], 3, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with string normal coordinates",
            request: [3, 0, [0, 3, 2], 3, ["a", 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with string radius",
            request: [3, 0, [0, 3, 2], "foo", [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with negative radius",
            request: [3, 0, [0, 3, 2], -3, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with zero radius",
            request: [3, 0, [0, 3, 2], 0, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with zero normal",
            request: [3, 0, [0, 3, 2], 3, [0, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with invalid normal direction",
            request: [3, 0, [0, 3, 2], 3, [0, 1, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle outside plane boundary",
            request: [3, 0, [0, 3, 2], 11, [1, 0, 0]],
            expected: {"status": "error"}
        },
        {
            name: "Create circle with center inside plane but boundary outside",
            request: [3, 0, [0, 11, 2], 3, [1, 0, 0]],
            expected: {"status": "error"}
        }
    ];

    for (const test of tests) {
        await runTest(test);
    }

    const circle = await runTest({
        name: "Create circle on plane",
        request: [3, 0, [0, 3, 2], 3, [1, 0, 0]],
        expected: {"status": "success"}
    });

    circleId = circle?.id;

    const updateTests = [
        {
            name: "Update circle",
            request: () => {
                checkId(circleId);
                return [3, circleId, [0, 5, 4], 4, [1, 0, 0]];
            },
            expected: {"status": "success"}
        },
        {
            name: "Update circle with center not on plane",
            request: () => {
                checkId(circleId);
                return [3, circleId, [2, 5, 4], 4, [1, 0, 0]];
            },
            expected: {"status": "error"}
        },
        {
            name: "Update circle with negative radius",
            request: () => {
                checkId(circleId);
                return [3, circleId, [0, 5, 4], -4, [1, 0, 0]];
            },
            expected: {"status": "error"}
        },
        {
            name: "Update circle with invalid normal",
            request: () => {
                checkId(circleId);
                return [3, circleId, [0, 5, 4], 4, [0, 0, 1]];
            },
            expected: {"status": "error"}
        },
        {
            name: "Update circle outside plane boundary",
            request: () => {
                checkId(circleId);
                return [3, circleId, [0, 11, 2], 4, [1, 0, 0]];
            },
            expected: {"status": "error"}
        }
    ];

    for (const test of updateTests) {
        await runTest(test);
    }

    await runTest({
        name: "Create circle touching plane boundary",
        request: [3, 0, [0, 3, 2], 10, [1, 0, 0]],
        expected: {"status": "success"}
    });

    await runTest({
        name: "Deactivate plane",
        request: () => {
            checkId(planeId);
            return [0, planeId, -3];
        },
        expected: {"status": "success"}
    });

    await runTest({
        name: "Update circle without active plane",
        request: () => {
            checkId(circleId);
            return [3, circleId, [0, 5, 4], 4, [1, 0, 0]];
        },
        expected: {"status": "error"}
    });

    await runTest({
        name: "Create another plane",
        request: [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
        expected: {"status": "success"}
    });

    await runTest({
        name: "Update circle belonging to another plane",
        request: () => {
            checkId(circleId);
            return [3, circleId, [0, 5, 4], 4, [1, 0, 0]];
        },
        expected: {"status": "error"}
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
