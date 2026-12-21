const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

const PLANE = 0;
const LINE = 1;

const CREATE = 0;
const ACTIVATE = -2;
const DEACTIVATE = -3;

const CENTER = [0, 0, 0];
const X = [1, 0, 0];
const Y = [0, 1, 0];
const Z = [0, 0, 1];
const LENGTH = 20;

// Rectangle vertices
const A = [-6, -4, 0];
const B = [6, -4, 0];
const C = [6, 4, 0];
const D = [-6, 4, 0];

// Trapezoid vertices
const NEW_C = [3, 4, 0];
const NEW_D = [-3, 4, 0];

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

        checkEqual(response.objects.point, [], "point IDs");
        checkEqual(response.objects.circle, [], "circle IDs");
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
    console.log("Scenario: Rectangle to Trapezoid\n");

    try {
        // Create TOP plane
        const plane = await runSetup({
            name: "Create TOP plane",
            request: [PLANE, CREATE, CENTER, X, Y, Z, LENGTH],
            expected: {status: "Plane created"}
        });

        const planeId = plane.id;

        // Create rectangle
        const lineAB = await runSetup({
            name: "Create rectangle line AB",
            request: [LINE, CREATE, A, B],
            expected: {status: "Line created"}
        });

        const lineBC = await runSetup({
            name: "Create rectangle line BC",
            request: [LINE, CREATE, B, C],
            expected: {status: "Line created"}
        });

        const lineCD = await runSetup({
            name: "Create rectangle line CD",
            request: [LINE, CREATE, C, D],
            expected: {status: "Line created"}
        });

        const lineDA = await runSetup({
            name: "Create rectangle line DA",
            request: [LINE, CREATE, D, A],
            expected: {status: "Line created"}
        });

        const lineIds = [
            lineAB.id,
            lineBC.id,
            lineCD.id,
            lineDA.id
        ];

        assert.equal(
            new Set([planeId, ...lineIds]).size,
            5,
            "Object IDs must be unique"
        );

        // Change rectangle to trapezoid
        await runSetup({
            name: "Update top line CD",
            request: [LINE, lineCD.id, NEW_C, NEW_D],
            expected: {status: "Line updated"}
        });

        await runSetup({
            name: "Update right line BC",
            request: [LINE, lineBC.id, B, NEW_C],
            expected: {status: "Line updated"}
        });

        await runSetup({
            name: "Update left line DA",
            request: [LINE, lineDA.id, NEW_D, A],
            expected: {status: "Line updated"}
        });

        // Deactivate plane
        await runSetup({
            name: "Deactivate TOP plane",
            request: [PLANE, planeId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        // Activate plane and verify objects
        await runSetup({
            name: "Activate TOP plane and verify trapezoid objects",
            request: [PLANE, planeId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: {
                    line: lineIds,
                    circle: [],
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