
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");
const assert = require("node:assert/strict");

const ws = new WebSocket("ws://localhost:9002");

const results = [];

let firstPlaneId;
let firstPointId;
let firstLineId;
let firstCircleId;

let secondPlaneId;
let secondPointId;
let secondLineId;
let secondCircleId;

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
        response.status === "Point created" ||
        response.status === "Point updated" ||
        response.status === "Line created" ||
        response.status === "Line updated" ||
        response.status === "Circle created" ||
        response.status === "Circle updated" ||
        response.status === "Objects deleted"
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

    if (request[0] === 4) {
        checkEqual(response.status, "Objects deleted", "status");
        checkEqual(response.ids, request[1], "ids");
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
            checkEqual(response.objects, expected.objects, "objects");
        }
    }
    else if (request[0] === 0 && request[2] === -3) {
        checkEqual(response.status, "Plane deactivated", "status");
        checkEqual(response.id, request[1], "id");
    }
    else if (request[0] === 2) {
        if (request[1] === 0) {
            checkEqual(response.status, "Point created", "status");
        } else {
            checkEqual(response.status, "Point updated", "status");
            checkEqual(response.id, request[1], "id");
        }

        checkEqual(response.point?.point, request[2], "point");
    }
    else if (request[0] === 1) {
        if (request[1] === 0) {
            checkEqual(response.status, "Line created", "status");
        } else {
            checkEqual(response.status, "Line updated", "status");
            checkEqual(response.id, request[1], "id");
        }

        checkEqual(response.line?.p1, request[2], "p1");
        checkEqual(response.line?.p2, request[3], "p2");
    }
    else if (request[0] === 3) {
        if (request[1] === 0) {
            checkEqual(response.status, "Circle created", "status");
        } else {
            checkEqual(response.status, "Circle updated", "status");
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
    console.log("Connected to Geometry Server!\n");

    try {
        const initialTests = [
            {
                name: "Delete with empty IDs",
                request: [4, []],
                expected: {
                    status: "error",
                    errorType: "InvalidRequestFormat"
                }
            },
            {
                name: "Delete with invalid ID",
                request: [4, [999]],
                expected: {
                    status: "error",
                    errorType: "InvalidObjectID"
                }
            },
            {
                name: "Delete with string ID",
                request: [4, ["a"]],
                expected: {
                    status: "error",
                    errorType: "InvalidRequestFormat"
                }
            },
            {
                name: "Delete with negative ID",
                request: [4, [-1]],
                expected: {
                    status: "error",
                    errorType: "InvalidRequestFormat"
                }
            }
        ];

        for (const test of initialTests) {
            await runTest(test);
        }

        const firstPlane = await runSetup({
            name: "Create first plane",
            request: [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
            expected: {status: "success"}
        });

        firstPlaneId = firstPlane.id;

        const firstPoint = await runSetup({
            name: "Create point on first plane",
            request: [2, 0, [0, 3, 4]],
            expected: {status: "success"}
        });

        firstPointId = firstPoint.id;

        const firstLine = await runSetup({
            name: "Create line on first plane",
            request: [1, 0, [0, 3, 2], [0, 5, 4]],
            expected: {status: "success"}
        });

        firstLineId = firstLine.id;

        const firstCircle = await runSetup({
            name: "Create circle on first plane",
            request: [3, 0, [0, 3, 2], 3, [1, 0, 0]],
            expected: {status: "success"}
        });

        firstCircleId = firstCircle.id;

        const firstPlaneTests = [
            {
                name: "Delete active plane",
                request: [4, [firstPlaneId]],
                expected: {
                    status: "error",
                    errorType: "CannotDeleteActivePlane"
                }
            },
            {
                name: "Delete plane and point together",
                request: [4, [firstPlaneId, firstPointId]],
                expected: {
                    status: "error",
                    errorType: "InvalidDeleteSelection"
                }
            },
            {
                name: "Delete with duplicate IDs",
                request: [4, [firstPointId, firstPointId]],
                expected: {
                    status: "error",
                    errorType: "InvalidRequestFormat"
                }
            },
            {
                name: "Delete valid and invalid objects together",
                request: [4, [firstPointId, 999]],
                expected: {
                    status: "error",
                    errorType: "InvalidObjectID"
                }
            },
            {
                name: "Update point after failed delete",
                request: [2, firstPointId, [0, 5, 4]],
                expected: {status: "success"}
            }
        ];

        for (const test of firstPlaneTests) {
            await runTest(test);
        }

        await runSetup({
            name: "Deactivate first plane",
            request: [0, firstPlaneId, -3],
            expected: {status: "success"}
        });

        await runTest({
            name: "Delete object without active plane",
            request: [4, [firstPointId]],
            expected: {
                status: "error",
                errorType: "NoActivePlane"
            }
        });

        const secondPlane = await runSetup({
            name: "Create second plane",
            request: [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
            expected: {status: "success"}
        });

        secondPlaneId = secondPlane.id;

        const secondPoint = await runSetup({
            name: "Create point on second plane",
            request: [2, 0, [0, 3, 4]],
            expected: {status: "success"}
        });

        secondPointId = secondPoint.id;

        const secondLine = await runSetup({
            name: "Create line on second plane",
            request: [1, 0, [0, 3, 2], [0, 5, 4]],
            expected: {status: "success"}
        });

        secondLineId = secondLine.id;

        const secondCircle = await runSetup({
            name: "Create circle on second plane",
            request: [3, 0, [0, 3, 2], 3, [1, 0, 0]],
            expected: {status: "success"}
        });

        secondCircleId = secondCircle.id;

        const secondPlaneTests = [
            {
                name: "Delete objects from different planes",
                request: [4, [secondPointId, firstPointId]],
                expected: {
                    status: "error",
                    errorType: "ObjectNotOnActivePlane"
                }
            },
            {
                name: "Delete objects from inactive plane",
                request: [4, [firstPointId, firstLineId, firstCircleId]],
                expected: {
                    status: "error",
                    errorType: "ObjectNotOnActivePlane"
                }
            },
            {
                name: "Delete inactive plane and active plane together",
                request: [4, [firstPlaneId, secondPlaneId]],
                expected: {
                    status: "error",
                    errorType: "CannotDeleteActivePlane"
                }
            },
            {
                name: "Delete inactive plane and object together",
                request: [4, [firstPlaneId, secondPointId]],
                expected: {
                    status: "error",
                    errorType: "InvalidDeleteSelection"
                }
            },
            {
                name: "Delete point line and circle from active plane",
                request: [4, [secondPointId, secondLineId, secondCircleId]],
                expected: {status: "success"}
            },
            {
                name: "Delete already deleted point",
                request: [4, [secondPointId]],
                expected: {
                    status: "error",
                    errorType: "InvalidObjectID"
                }
            },
            {
                name: "Update deleted point",
                request: [2, secondPointId, [0, 5, 4]],
                expected: {
                    status: "error",
                    errorType: "InvalidPointID"
                }
            },
            {
                name: "Update deleted line",
                request: [1, secondLineId, [0, 4, 3], [0, 6, 5]],
                expected: {
                    status: "error",
                    errorType: "InvalidLineID"
                }
            },
            {
                name: "Update deleted circle",
                request: [3, secondCircleId, [0, 5, 4], 4, [1, 0, 0]],
                expected: {
                    status: "error",
                    errorType: "InvalidCircleID"
                }
            }
        ];

        for (const test of secondPlaneTests) {
            await runTest(test);
        }

        await runSetup({
            name: "Deactivate second plane",
            request: [0, secondPlaneId, -3],
            expected: {status: "success"}
        });

        await runSetup({
            name: "Activate first plane after failed delete",
            request: [0, firstPlaneId, -2],
            expected: {
                status: "success",
                objects: {
                    circle: [firstCircleId],
                    line: [firstLineId],
                    point: [firstPointId]
                }
            }
        });

        await runSetup({
            name: "Deactivate first plane",
            request: [0, firstPlaneId, -3],
            expected: {status: "success"}
        });

        await runTest({
            name: "Delete multiple inactive planes",
            request: [4, [firstPlaneId, secondPlaneId]],
            expected: {status: "success"}
        });

        await runTest({
            name: "Activate deleted first plane",
            request: [0, firstPlaneId, -2],
            expected: {
                status: "error",
                errorType: "InvalidPlaneID"
            }
        });

        await runTest({
            name: "Activate deleted second plane",
            request: [0, secondPlaneId, -2],
            expected: {
                status: "error",
                errorType: "InvalidPlaneID"
            }
        });

        await runSetup({
            name: "Create third plane",
            request: [0, 0, [0, 3, 2], [0, 1, 0], [0, 0, 1], [1, 0, 0], 20],
            expected: {status: "success"}
        });

        const cascadeDeleteTests = [
            {
                name: "Delete point belonging to deleted plane",
                request: [4, [firstPointId]],
                expected: {
                    status: "error",
                    errorType: "InvalidObjectID"
                }
            },
            {
                name: "Delete line belonging to deleted plane",
                request: [4, [firstLineId]],
                expected: {
                    status: "error",
                    errorType: "InvalidObjectID"
                }
            },
            {
                name: "Delete circle belonging to deleted plane",
                request: [4, [firstCircleId]],
                expected: {
                    status: "error",
                    errorType: "InvalidObjectID"
                }
            }
        ];

        for (const test of cascadeDeleteTests) {
            await runTest(test);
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
