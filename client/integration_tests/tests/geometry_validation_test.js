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
const DELETE = 4;

const CREATE = 0;
const ACTIVATE = -2;
const DEACTIVATE = -3;

// TOP plane
const CENTER_TOP = [0, 0, 0];
const X_TOP = [1, 0, 0];
const Y_TOP = [0, 1, 0];
const Z_TOP = [0, 0, 1];

// RIGHT plane
const CENTER_RIGHT = [0, 0, 0];
const X_RIGHT = [0, 1, 0];
const Y_RIGHT = [0, 0, 1];
const Z_RIGHT = [1, 0, 0];

const LENGTH = 20;
const HALF = LENGTH / 2;

const SMALL_OFFSET = 1e-10;
const LARGE_OFFSET = 1e-6;

// Initial geometry
const POINT_POSITION = [-4, 5, 0];

const P1 = [-6, -6, 0];
const P2 = [6, -6, 0];

const CIRCLE_CENTER = [0, 0, 0];
const RADIUS = 3;
const NORMAL = [0, 0, 1];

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
    // Negative tests
    if (expected.status === "error") {
        assert.ok(
            response.status === "error" ||
            (
                typeof response.status === "string" &&
                response.status.startsWith("error : ")
            ),
            `Expected error, received: ${response.status}`
        );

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

    // Positive tests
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

        for (const type of ["point", "line", "circle"]) {
            checkEqual(
                [...response.objects[type]].sort((a, b) => a - b),
                [...expected.objects[type]].sort((a, b) => a - b),
                `${type} IDs`
            );
        }
    }

    // Deactivate plane
    else if (request[0] === PLANE && request[2] === DEACTIVATE) {
        checkEqual(response.id, request[1], "id");
    }

    // Create or update point
    else if (request[0] === POINT) {
        if (request[1] !== CREATE) {
            checkEqual(response.id, request[1], "id");
        }

        checkEqual(response.point?.point, request[2], "point");
    }

    // Create or update line
    else if (request[0] === LINE) {
        if (request[1] !== CREATE) {
            checkEqual(response.id, request[1], "id");
        }

        checkEqual(response.line?.p1, request[2], "p1");
        checkEqual(response.line?.p2, request[3], "p2");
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
    console.log("Scenario: Geometry Validation and State Consistency\n");

    try {
        // ==========================================
        // 1. CREATE INITIAL GEOMETRY
        // ==========================================

        const topPlane = await runSetup({
            name: "Create TOP plane",
            request: [
                PLANE, CREATE,
                CENTER_TOP,
                X_TOP, Y_TOP, Z_TOP,
                LENGTH
            ],
            expected: {status: "Plane created"}
        });

        const topPlaneId = topPlane.id;

        const point = await runSetup({
            name: "Create point on TOP plane",
            request: [POINT, CREATE, POINT_POSITION],
            expected: {status: "Point created"}
        });

        const pointId = point.id;

        const line = await runSetup({
            name: "Create line on TOP plane",
            request: [LINE, CREATE, P1, P2],
            expected: {status: "Line created"}
        });

        const lineId = line.id;

        const circle = await runSetup({
            name: "Create circle on TOP plane",
            request: [
                CIRCLE, CREATE,
                CIRCLE_CENTER, RADIUS, NORMAL
            ],
            expected: {status: "Circle created"}
        });

        const circleId = circle.id;

        const topObjects = {
            point: [pointId],
            line: [lineId],
            circle: [circleId]
        };

        // ==========================================
        // 2. FAILED UPDATE
        // ==========================================

        const failedUpdateTests = [
            {
                name: "Update point outside plane",
                request: [POINT, pointId, [11, 5, 0]],
                expected: {
                    status: "error",
                    errorType: "PointNotOnPlane"
                }
            },
            {
                name: "Update line outside plane",
                request: [LINE, lineId, P1, [11, -6, 0]],
                expected: {
                    status: "error",
                    errorType: "LineNotOnPlane"
                }
            },
            {
                name: "Update circle outside plane",
                request: [
                    CIRCLE, circleId,
                    [8, 8, 0], RADIUS, NORMAL
                ],
                expected: {
                    status: "error",
                    errorType: "CircleNotOnPlane"
                }
            },
            {
                name: "Update line with identical endpoints",
                request: [LINE, lineId, P1, P1],
                expected: {status: "error"}
            },
            {
                name: "Update circle with negative radius",
                request: [
                    CIRCLE, circleId,
                    CIRCLE_CENTER, -3, NORMAL
                ],
                expected: {status: "error"}
            },
            {
                name: "Update circle with invalid normal",
                request: [
                    CIRCLE, circleId,
                    CIRCLE_CENTER, RADIUS, [1, 0, 0]
                ],
                expected: {status: "error"}
            }
        ];

        for (const test of failedUpdateTests) {
            await runTest(test);
        }

        await runSetup({
            name: "Deactivate TOP plane after failed updates",
            request: [PLANE, topPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        await runSetup({
            name: "Activate TOP plane and verify existing objects",
            request: [PLANE, topPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: topObjects
            }
        });

        // ==========================================
        // 3. CROSS-PLANE MODIFICATION
        // ==========================================

        await runSetup({
            name: "Deactivate TOP plane",
            request: [PLANE, topPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        const rightPlane = await runSetup({
            name: "Create RIGHT plane",
            request: [
                PLANE, CREATE,
                CENTER_RIGHT,
                X_RIGHT, Y_RIGHT, Z_RIGHT,
                LENGTH
            ],
            expected: {status: "Plane created"}
        });

        const rightPlaneId = rightPlane.id;

        const rightCircle = await runSetup({
            name: "Create circle on RIGHT plane",
            request: [
                CIRCLE, CREATE,
                [0, 0, 0], 3, Z_RIGHT
            ],
            expected: {status: "Circle created"}
        });

        const rightCircleId = rightCircle.id;

        const rightObjects = {
            point: [],
            line: [],
            circle: [rightCircleId]
        };

        const crossPlaneTests = [
            {
                name: "Update TOP point while RIGHT plane is active",
                request: [POINT, pointId, [0, 3, 4]],
                expected: {status: "error"}
            },
            {
                name: "Update TOP line while RIGHT plane is active",
                request: [
                    LINE, lineId,
                    [0, 1, 1], [0, 5, 5]
                ],
                expected: {status: "error"}
            },
            {
                name: "Update TOP circle while RIGHT plane is active",
                request: [
                    CIRCLE, circleId,
                    [0, 0, 0], 3, Z_RIGHT
                ],
                expected: {
                    status: "error",
                    errorType: "CircleNotOnActivePlane"
                }
            },
            {
                name: "Delete TOP objects while RIGHT plane is active",
                request: [DELETE, [pointId, lineId, circleId]],
                expected: {
                    status: "error",
                    errorType: "ObjectNotOnActivePlane"
                }
            },
            {
                name: "Activate TOP plane while RIGHT plane is active",
                request: [PLANE, topPlaneId, ACTIVATE],
                expected: {status: "error"}
            }
        ];

        for (const test of crossPlaneTests) {
            await runTest(test);
        }

        await runSetup({
            name: "Deactivate RIGHT plane",
            request: [PLANE, rightPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        await runSetup({
            name: "Activate RIGHT plane and verify objects",
            request: [PLANE, rightPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: rightObjects
            }
        });

        await runSetup({
            name: "Deactivate RIGHT plane again",
            request: [PLANE, rightPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        await runSetup({
            name: "Activate TOP plane after cross-plane tests",
            request: [PLANE, topPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: topObjects
            }
        });

        await runTest({
            name: "Update RIGHT circle while TOP plane is active",
            request: [
                CIRCLE, rightCircleId,
                CIRCLE_CENTER, RADIUS, NORMAL
            ],
            expected: {
                status: "error",
                errorType: "CircleNotOnActivePlane"
            }
        });

        // ==========================================
        // 4. BOUNDARY AND NUMERICAL PRECISION
        // ==========================================

        const boundaryTests = [
            // Point boundary
            {
                name: "Update point exactly on plane boundary",
                request: [POINT, pointId, [HALF, 0, 0]],
                expected: {status: "Point updated"}
            },
            {
                name: "Update point slightly outside boundary within epsilon",
                request: [
                    POINT, pointId,
                    [HALF + SMALL_OFFSET, 0, 0]
                ],
                expected: {status: "Point updated"}
            },
            {
                name: "Update point outside boundary beyond epsilon",
                request: [
                    POINT, pointId,
                    [HALF + LARGE_OFFSET, 0, 0]
                ],
                expected: {
                    status: "error",
                    errorType: "PointNotOnPlane"
                }
            },

            // Point distance from plane
            {
                name: "Update point off plane within epsilon",
                request: [
                    POINT, pointId,
                    [0, 0, SMALL_OFFSET]
                ],
                expected: {status: "Point updated"}
            },
            {
                name: "Update point off plane beyond epsilon",
                request: [
                    POINT, pointId,
                    [0, 0, LARGE_OFFSET]
                ],
                expected: {
                    status: "error",
                    errorType: "PointNotOnPlane"
                }
            },

            // Line boundary
            {
                name: "Update line exactly on plane boundary",
                request: [
                    LINE, lineId,
                    [-HALF, 0, 0], [HALF, 0, 0]
                ],
                expected: {status: "Line updated"}
            },
            {
                name: "Update line endpoint within epsilon",
                request: [
                    LINE, lineId,
                    [-HALF, 0, 0],
                    [HALF + SMALL_OFFSET, 0, 0]
                ],
                expected: {status: "Line updated"}
            },
            {
                name: "Update line endpoint beyond epsilon",
                request: [
                    LINE, lineId,
                    [-HALF, 0, 0],
                    [HALF + LARGE_OFFSET, 0, 0]
                ],
                expected: {
                    status: "error",
                    errorType: "LineNotOnPlane"
                }
            },
            {
                name: "Update line off plane within epsilon",
                request: [
                    LINE, lineId,
                    [-5, 0, SMALL_OFFSET],
                    [5, 0, SMALL_OFFSET]
                ],
                expected: {status: "Line updated"}
            },
            {
                name: "Update line off plane beyond epsilon",
                request: [
                    LINE, lineId,
                    [-5, 0, LARGE_OFFSET],
                    [5, 0, LARGE_OFFSET]
                ],
                expected: {
                    status: "error",
                    errorType: "LineNotOnPlane"
                }
            },

            // Circle boundary
            {
                name: "Update circle tangent to plane boundary",
                request: [
                    CIRCLE, circleId,
                    [HALF - RADIUS, 0, 0],
                    RADIUS, NORMAL
                ],
                expected: {status: "Circle updated"}
            },
            {
                name: "Update circle outside boundary within epsilon",
                request: [
                    CIRCLE, circleId,
                    [HALF - RADIUS + SMALL_OFFSET, 0, 0],
                    RADIUS, NORMAL
                ],
                expected: {status: "Circle updated"}
            },
            {
                name: "Update circle outside boundary beyond epsilon",
                request: [
                    CIRCLE, circleId,
                    [HALF - RADIUS + LARGE_OFFSET, 0, 0],
                    RADIUS, NORMAL
                ],
                expected: {
                    status: "error",
                    errorType: "CircleNotOnPlane"
                }
            },
            {
                name: "Update circle off plane within epsilon",
                request: [
                    CIRCLE, circleId,
                    [0, 0, SMALL_OFFSET],
                    RADIUS, NORMAL
                ],
                expected: {status: "Circle updated"}
            },
            {
                name: "Update circle off plane beyond epsilon",
                request: [
                    CIRCLE, circleId,
                    [0, 0, LARGE_OFFSET],
                    RADIUS, NORMAL
                ],
                expected: {
                    status: "error",
                    errorType: "CircleNotOnPlane"
                }
            }
        ];

        for (const test of boundaryTests) {
            await runTest(test);
        }

        // ==========================================
        // 5. VERIFY OBJECTS ARE STILL USABLE
        // ==========================================

        await runSetup({
            name: "Restore point to initial position",
            request: [POINT, pointId, POINT_POSITION],
            expected: {status: "Point updated"}
        });

        await runSetup({
            name: "Restore line to initial position",
            request: [LINE, lineId, P1, P2],
            expected: {status: "Line updated"}
        });

        await runSetup({
            name: "Restore circle to initial position",
            request: [
                CIRCLE, circleId,
                CIRCLE_CENTER, RADIUS, NORMAL
            ],
            expected: {status: "Circle updated"}
        });

        // Final verification
        await runSetup({
            name: "Deactivate TOP plane after validation tests",
            request: [PLANE, topPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        await runSetup({
            name: "Activate TOP plane and verify final objects",
            request: [PLANE, topPlaneId, ACTIVATE],
            expected: {
                status: "Plane activated",
                objects: topObjects
            }
        });

        await runSetup({
            name: "Deactivate TOP plane before final RIGHT verification",
            request: [PLANE, topPlaneId, DEACTIVATE],
            expected: {status: "Plane deactivated"}
        });

        await runSetup({
            name: "Activate RIGHT plane and verify final objects",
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