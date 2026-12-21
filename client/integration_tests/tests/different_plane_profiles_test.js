const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

const PLANE = 0;
const LINE = 1;
const POINT = 2;
const CIRCLE = 3;

const CREATE = 0;
const ACTIVATE = -2;
const DEACTIVATE = -3;

// TOP plane parameters
const CENTER_TOP = [0, 0, 0];
const X_TOP = [1, 0, 0];
const Y_TOP = [0, 1, 0];
const Z_TOP = [0, 0, 1];
const LENGTH_TOP = 20;

// RIGHT plane parameters
const CENTER_RIGHT = [0, 0, 0];
const X_RIGHT = [0, 1, 0];
const Y_RIGHT = [0, 0, 1];
const Z_RIGHT = [1, 0, 0];
const LENGTH_RIGHT = 20;

// Rectangle vertices on TOP plane
const A = [-6, -4, 0];
const B = [6, -4, 0];
const C = [6, 4, 0];
const D = [-6, 4, 0];

// Updated rectangle vertices
const NEW_B = [8, -4, 0];
const NEW_C = [8, 4, 0];

// Circle parameters on RIGHT plane
const CIRCLE_CENTER = [0, 0, 0];
const RADIUS = 3;
const NEW_RADIUS = 5;
const NORMAL = [1, 0, 0];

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
            [...response.objects.line].sort((a, b) => a - b),
            [...expected.objects.line].sort((a, b) => a - b),
            "line IDs"
        );

        checkEqual(
            [...response.objects.point].sort((a, b) => a - b),
            [...expected.objects.point].sort((a, b) => a - b),
            "point IDs"
        );

        checkEqual(
            [...response.objects.circle].sort((a, b) => a - b),
            [...expected.objects.circle].sort((a, b) => a - b),
            "circle IDs"
        );
    }

    // Deactivate plane
    else if (request[0] === PLANE && request[2] === DEACTIVATE) {
        checkEqual(response.id, request[1], "id");
    }

    // Create or update line
    else if (request[0] === LINE) {
        if (request[1] !== CREATE) {
            checkEqual(response.id, request[1], "id");
        }

        checkEqual(response.line?.p1, request[2], "p1");
        checkEqual(response.line?.p2, request[3], "p2");
    }

    // Create or update point
    else if (request[0] === POINT) {
        if (request[1] !== CREATE) {
            checkEqual(response.id, request[1], "id");
        }

        checkEqual(response.point?.point, request[2], "point");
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
    console.log("Scenario: Create Two Profiles on Different Planes\n");

    try {
        // Create TOP plane
        const topPlane = await runSetup({
            name: "Create TOP plane",
            request: [
                PLANE, CREATE,
                CENTER_TOP,
                X_TOP, Y_TOP, Z_TOP,
                LENGTH_TOP
            ],
            expected: {status: "Plane created"}
        });

        const topPlaneId = topPlane.id;

        // Create rectangle on TOP plane
        const lineAB = await runSetup({
            name: "Create line AB on TOP plane",
            request: [LINE, CREATE, A, B],
            expected: {status: "Line created"}
        });

        const lineBC = await runSetup({
            name: "Create line BC on TOP plane",
            request: [LINE, CREATE, B, C],
            expected: {status: "Line created"}
        });

        const lineCD = await runSetup({
            name: "Create line CD on TOP plane",
            request: [LINE, CREATE, C, D],
            expected: {status: "Line created"}
        });

        const lineDA = await runSetup({
            name: "Create line DA on TOP plane",
            request: [LINE, CREATE, D, A],
            expected: {status: "Line created"}
        });

        const lineIds = [
            lineAB.id,
            lineBC.id,
            lineCD.id,
            lineDA.id
        ];

        // Deactivate TOP plane
        await runSetup({
            name: "Deactivate TOP plane",
            request: [PLANE, topPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        // Create RIGHT plane
        const rightPlane = await runSetup({
            name: "Create RIGHT plane",
            request: [
                PLANE, CREATE,
                CENTER_RIGHT,
                X_RIGHT, Y_RIGHT, Z_RIGHT,
                LENGTH_RIGHT
            ],
            expected: {status: "Plane created"}
        });

        const rightPlaneId = rightPlane.id;

        // Create point on RIGHT plane
        const point = await runSetup({
            name: "Create center point on RIGHT plane",
            request: [POINT, CREATE, CIRCLE_CENTER],
            expected: {status: "Point created"}
        });

        const pointId = point.id;

        // Create circle on RIGHT plane
        const circle = await runSetup({
            name: "Create circle on RIGHT plane",
            request: [
                CIRCLE, CREATE,
                CIRCLE_CENTER, RADIUS, NORMAL
            ],
            expected: {status: "Circle created"}
        });

        const circleId = circle.id;

        // Verify unique IDs
        assert.equal(
            new Set([
                topPlaneId,
                rightPlaneId,
                ...lineIds,
                pointId,
                circleId
            ]).size,
            8,
            "Object IDs must be unique"
        );

        // Expected objects on each plane
        const topObjects = {
            line: lineIds,
            point: [],
            circle: []
        };

        const rightObjects = {
            line: [],
            point: [pointId],
            circle: [circleId]
        };

        // Deactivate RIGHT plane
        await runSetup({
            name: "Deactivate RIGHT plane",
            request: [PLANE, rightPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        // Activate TOP plane
        await runSetup({
            name: "Activate TOP plane",
            request: [PLANE, topPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: topObjects
            }
        });

        // Update rectangle on TOP plane
        await runSetup({
            name: "Update line AB on TOP plane",
            request: [LINE, lineAB.id, A, NEW_B],
            expected: {status: "Line updated"}
        });

        await runSetup({
            name: "Update line BC on TOP plane",
            request: [LINE, lineBC.id, NEW_B, NEW_C],
            expected: {status: "Line updated"}
        });

        await runSetup({
            name: "Update line CD on TOP plane",
            request: [LINE, lineCD.id, NEW_C, D],
            expected: {status: "Line updated"}
        });

        // Deactivate TOP plane
        await runSetup({
            name: "Deactivate TOP plane after update",
            request: [PLANE, topPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        // Activate RIGHT plane
        await runSetup({
            name: "Activate RIGHT plane",
            request: [PLANE, rightPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: rightObjects
            }
        });

        // Update circle radius
        await runSetup({
            name: "Update circle radius on RIGHT plane",
            request: [
                CIRCLE, circleId,
                CIRCLE_CENTER, NEW_RADIUS, NORMAL
            ],
            expected: {status: "Circle updated"}
        });

        // Deactivate RIGHT plane
        await runSetup({
            name: "Deactivate RIGHT plane after update",
            request: [PLANE, rightPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        // Final verification of TOP plane
        await runSetup({
            name: "Activate TOP plane and verify rectangle objects",
            request: [PLANE, topPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: topObjects
            }
        });

        await runSetup({
            name: "Deactivate TOP plane",
            request: [PLANE, topPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        // Final verification of RIGHT plane
        await runSetup({
            name: "Activate RIGHT plane and verify objects",
            request: [PLANE, rightPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: rightObjects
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