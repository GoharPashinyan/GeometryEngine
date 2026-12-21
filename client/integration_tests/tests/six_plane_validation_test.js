const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

let passedTests = 0;
let totalTests = 0;

const planes = [
    {
        name: "TOP",
        x: [1, 0, 0],
        y: [0, 1, 0],
        z: [0, 0, 1]
    },
    {
        name: "BOTTOM",
        x: [1, 0, 0],
        y: [0, -1, 0],
        z: [0, 0, -1]
    },
    {
        name: "FRONT",
        x: [1, 0, 0],
        y: [0, 0, -1],
        z: [0, 1, 0]
    },
    {
        name: "BACK",
        x: [1, 0, 0],
        y: [0, 0, 1],
        z: [0, -1, 0]
    },
    {
        name: "RIGHT",
        x: [0, 1, 0],
        y: [0, 0, 1],
        z: [1, 0, 0]
    },
    {
        name: "LEFT",
        x: [0, 1, 0],
        y: [0, 0, -1],
        z: [-1, 0, 0]
    }
];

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
        response.status === "Plane activated" ||
        response.status === "Plane deactivated" ||
        response.status === "Line created" ||
        response.status === "Circle created" ||
        response.status === "Point created"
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

        if (expected.errorType) {
            checkEqual(
                response.status,
                `error : ${expected.errorType}`,
                "errorType"
            );
        }

        return;
    }

    checkId(response.id);

    if (request[0] === 0 && request[1] === 0) {
        checkEqual(response.status, "Plane created", "status");
        checkEqual(response.plane?.center, request[2], "center");
        checkEqual(response.plane?.x, request[3], "x");
        checkEqual(response.plane?.y, request[4], "y");
        checkEqual(response.plane?.z, request[5], "z");
        checkEqual(response.plane?.length, request[6], "length");
    }
    else if (request[0] === 0 && request[2] === -2) {
        checkEqual(response.status, "Plane activated", "status");
        checkEqual(response.id, request[1], "id");

        if (expected.objects) {
            for (const type of ["circle", "line", "point"]) {
                checkEqual(
                    [...response.objects[type]].sort((a, b) => a - b),
                    [...expected.objects[type]].sort((a, b) => a - b),
                    type
                );
            }
        }
    }
    else if (request[0] === 0 && request[2] === -3) {
        checkEqual(response.status, "Plane deactivated", "status");
        checkEqual(response.id, request[1], "id");
    }
    else if (request[0] === 1) {
        checkEqual(response.status, "Line created", "status");
        checkEqual(response.line?.p1, request[2], "p1");
        checkEqual(response.line?.p2, request[3], "p2");
    }
    else if (request[0] === 2) {
        checkEqual(response.status, "Point created", "status");
        checkEqual(response.point?.point, request[2], "point");
    }
    else if (request[0] === 3) {
        checkEqual(response.status, "Circle created", "status");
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

function toGlobal(plane, x, y, z = 0) {
    return [
        x * plane.x[0] + y * plane.y[0] + z * plane.z[0],
        x * plane.x[1] + y * plane.y[1] + z * plane.z[1],
        x * plane.x[2] + y * plane.y[2] + z * plane.z[2]
    ].map(value => value === 0 ? 0 : value);
}

async function testPlane(plane) {
    console.log("--------------------------------");
    console.log(`Testing ${plane.name} plane`);
    console.log("--------------------------------\n");

    const lineIds = [];
    const circleIds = [];
    const pointIds = [];

    await runSetup({
        name: `Activate ${plane.name} plane`,
        request: [0, plane.id, -2],
        expected: {
            status: "success",
            objects: {
                circle: [],
                line: [],
                point: []
            }
        }
    });

    await runTest({
        name: `${plane.name}: Create line outside plane boundary`,
        request: [
            1, 0,
            toGlobal(plane, 0, 0),
            toGlobal(plane, 11, 0)
        ],
        expected: {
            status: "error",
            errorType: "LineNotOnPlane"
        }
    });

    await runTest({
        name: `${plane.name}: Create line outside plane surface`,
        request: [
            1, 0,
            toGlobal(plane, 0, 0, 1),
            toGlobal(plane, 5, 0, 1)
        ],
        expected: {
            status: "error",
            errorType: "LineNotOnPlane"
        }
    });

    await runTest({
        name: `${plane.name}: Create line with identical endpoints`,
        request: [
            1, 0,
            toGlobal(plane, 2, 3),
            toGlobal(plane, 2, 3)
        ],
        expected: {status: "error"}
    });

    const line = await runSetup({
        name: `${plane.name}: Create valid line`,
        request: [
            1, 0,
            toGlobal(plane, -5, 2),
            toGlobal(plane, 5, 2)
        ],
        expected: {status: "success"}
    });

    lineIds.push(line.id);

    const boundaryLine = await runSetup({
        name: `${plane.name}: Create line on plane boundary`,
        request: [
            1, 0,
            toGlobal(plane, -10, 10),
            toGlobal(plane, 10, 10)
        ],
        expected: {status: "success"}
    });

    lineIds.push(boundaryLine.id);

    const smallCircle = await runSetup({
        name: `${plane.name}: Create circle with very small radius`,
        request: [
            3, 0,
            toGlobal(plane, 0, 0),
            0.001,
            plane.z
        ],
        expected: {status: "success"}
    });

    circleIds.push(smallCircle.id);

    await runTest({
        name: `${plane.name}: Create circle with zero radius`,
        request: [
            3, 0,
            toGlobal(plane, 0, 0),
            0,
            plane.z
        ],
        expected: {status: "error"}
    });

    await runTest({
        name: `${plane.name}: Create circle with negative radius`,
        request: [
            3, 0,
            toGlobal(plane, 0, 0),
            -3,
            plane.z
        ],
        expected: {status: "error"}
    });

    const maxCircle = await runSetup({
        name: `${plane.name}: Create circle with maximum fitting radius`,
        request: [
            3, 0,
            toGlobal(plane, 0, 0),
            10,
            plane.z
        ],
        expected: {status: "success"}
    });

    circleIds.push(maxCircle.id);

    await runTest({
        name: `${plane.name}: Create circle outside plane boundary`,
        request: [
            3, 0,
            toGlobal(plane, 0, 0),
            11,
            plane.z
        ],
        expected: {
            status: "error",
            errorType: "CircleNotOnPlane"
        }
    });

    await runTest({
        name: `${plane.name}: Create circle with invalid normal`,
        request: [
            3, 0,
            toGlobal(plane, 0, 0),
            3,
            plane.x
        ],
        expected: {status: "error"}
    });

    const oppositeCircle = await runSetup({
        name: `${plane.name}: Create circle with opposite normal`,
        request: [
            3, 0,
            toGlobal(plane, 0, 0),
            3,
            toGlobal(plane, 0, 0, -1)
        ],
        expected: {status: "success"}
    });

    circleIds.push(oppositeCircle.id);

    await runTest({
        name: `${plane.name}: Create point outside plane boundary`,
        request: [
            2, 0,
            toGlobal(plane, 11, 0)
        ],
        expected: {
            status: "error",
            errorType: "PointNotOnPlane"
        }
    });

    await runTest({
        name: `${plane.name}: Create point outside plane surface`,
        request: [
            2, 0,
            toGlobal(plane, 0, 0, 1)
        ],
        expected: {
            status: "error",
            errorType: "PointNotOnPlane"
        }
    });

    const cornerPoint = await runSetup({
        name: `${plane.name}: Create point on plane corner`,
        request: [
            2, 0,
            toGlobal(plane, 10, 10)
        ],
        expected: {status: "success"}
    });

    pointIds.push(cornerPoint.id);

    await runSetup({
        name: `Deactivate ${plane.name} plane`,
        request: [0, plane.id, -3],
        expected: {status: "success"}
    });

    await runSetup({
        name: `Activate ${plane.name} plane and verify objects`,
        request: [0, plane.id, -2],
        expected: {
            status: "success",
            objects: {
                circle: circleIds,
                line: lineIds,
                point: pointIds
            }
        }
    });

    await runSetup({
        name: `Deactivate ${plane.name} plane`,
        request: [0, plane.id, -3],
        expected: {status: "success"}
    });
}

async function runTests() {
    console.log("Connected to Geometry Server!\n");

    try {
        // Create all six planes.
        for (const plane of planes) {
            const response = await runSetup({
                name: `Create ${plane.name} plane`,
                request: [
                    0, 0,
                    [0, 0, 0],
                    plane.x,
                    plane.y,
                    plane.z,
                    20
                ],
                expected: {status: "success"}
            });

            plane.id = response.id;

            await runSetup({
                name: `Deactivate ${plane.name} plane`,
                request: [0, plane.id, -3],
                expected: {status: "success"}
            });
        }

        // Test geometry on each plane.
        for (const plane of planes) {
            await testPlane(plane);
        }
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

        ws.close();
    }
}

ws.on("open", runTests);

ws.on("error", error => {
    console.error("WebSocket error:", error.message);
    process.exitCode = 1;
});