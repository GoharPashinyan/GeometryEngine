const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

const PLANE = 0;
const CIRCLE = 3;

const CREATE = 0;
const ACTIVATE = -2;
const DEACTIVATE = -3;

// Plane parameters
const CENTER = [0, 0, 0];
const X = [1, 0, 0];
const Y = [0, 1, 0];
const Z = [0, 0, 1];
const LENGTH = 20;

// Circle parameters
const RADIUS = 3;
const NORMAL = [0, 0, 1];

// Circle positions
const CENTER_CIRCLE = [0, 0, 0];
const TOP_LEFT = [-7, 7, 0];
const TOP_RIGHT = [7, 7, 0];
const BOTTOM_LEFT = [-7, -7, 0];
const BOTTOM_RIGHT = [7, -7, 0];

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
        const entries = Object.entries(data).filter(
            ([key, value]) => value !== undefined
        );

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
    checkEqual(response.status, expected.status, "status");

    checkId(response.id);

    // Create plane
    if (request[0] === PLANE && request[1] === CREATE) {
        checkEqual(response.plane?.center, request[2], "center");
        checkEqual(response.plane?.x, request[3], "x");
        checkEqual(response.plane?.y, request[4], "y");
        checkEqual(response.plane?.z, request[5], "z");
        checkEqual(response.plane?.length, request[6], "length");
    }

    // Activate plane
    else if (request[0] === PLANE && request[2] === ACTIVATE) {
        checkEqual(response.id, request[1], "id");

        checkEqual(
            [...response.objects.circle].sort((a, b) => a - b),
            [...expected.objects.circle].sort((a, b) => a - b),
            "circle IDs"
        );

        checkEqual(response.objects.line, [], "line IDs");
        checkEqual(response.objects.point, [], "point IDs");
    }

    // Deactivate plane
    else if (request[0] === PLANE && request[2] === DEACTIVATE) {
        checkEqual(response.id, request[1], "id");
    }

    // Create or update circle
    else if (request[0] === CIRCLE) {
        if (request[1] !== CREATE) {
            checkEqual(response.id, request[1], "id");
        }

        checkEqual(response.circle?.center, request[2], "center");
        checkEqual(response.circle?.radius, request[3], "radius");
        checkEqual(response.circle?.normal, request[4], "normal");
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
    }
    catch (error) {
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

async function runSetup(test) {
    const response = await runTest(test);

    if (!response) {
        throw new Error(`Setup failed: ${test.name}`);
    }

    return response;
}

async function runTests() {
    console.log("Connected to Geometry Server!");
    console.log("Scenario: Circle Position and Boundary\n");

    try {
        // Create TOP plane
        const plane = await runSetup({
            name: "Create TOP plane",
            request: [PLANE, CREATE, CENTER, X, Y, Z, LENGTH],
            expected: {status: "Plane created"}
        });

        const planeId = plane.id;

        // Create circle at plane center
        const firstCircle = await runSetup({
            name: "Create circle at plane center",
            request: [CIRCLE, CREATE, CENTER_CIRCLE, RADIUS, NORMAL],
            expected: {status: "Circle created"}
        });

        const firstCircleId = firstCircle.id;

        // Move first circle to top left corner
        await runSetup({
            name: "Move circle to top left corner",
            request: [CIRCLE, firstCircleId, TOP_LEFT, RADIUS, NORMAL],
            expected: {status: "Circle updated"}
        });

        // Create circle at top right corner
        const secondCircle = await runSetup({
            name: "Create circle at top right corner",
            request: [CIRCLE, CREATE, TOP_RIGHT, RADIUS, NORMAL],
            expected: {status: "Circle created"}
        });

        // Create circle at bottom left corner
        const thirdCircle = await runSetup({
            name: "Create circle at bottom left corner",
            request: [CIRCLE, CREATE, BOTTOM_LEFT, RADIUS, NORMAL],
            expected: {status: "Circle created"}
        });

        // Create circle at bottom right corner
        const fourthCircle = await runSetup({
            name: "Create circle at bottom right corner",
            request: [CIRCLE, CREATE, BOTTOM_RIGHT, RADIUS, NORMAL],
            expected: {status: "Circle created"}
        });

        const circleIds = [
            firstCircleId,
            secondCircle.id,
            thirdCircle.id,
            fourthCircle.id
        ];

        // Verify unique IDs
        assert.equal(
            new Set([planeId, ...circleIds]).size,
            5,
            "Object IDs must be unique"
        );

        // Deactivate plane
        await runSetup({
            name: "Deactivate TOP plane",
            request: [PLANE, planeId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        // Activate plane and verify objects
        await runSetup({
            name: "Activate TOP plane and verify circles",
            request: [PLANE, planeId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: {
                    circle: circleIds,
                    line: [],
                    point: []
                }
            }
        });
    }
    catch (error) {
        console.error(error.message);
        process.exitCode = 1;
    }
    finally {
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

        console.log("Results saved to data.json");

        ws.close();
    }
}

ws.on("open", runTests);

ws.on("error", error => {
    console.error("WebSocket error:", error.message);
    process.exitCode = 1;
});