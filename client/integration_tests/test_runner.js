const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");

const testFile = process.argv[2];

if (!testFile) {
    console.error("Please provide a test file path.");
    process.exit(1);
}

const testFilePath = path.resolve(testFile);

if (!fs.existsSync(testFilePath)) {
    console.error(`Test file not found: ${testFilePath}`);
    process.exit(1);
}

const tests = JSON.parse(
    fs.readFileSync(testFilePath, "utf8")
);

if (!Array.isArray(tests) || tests.length === 0) {
    console.error("Test file must contain a non-empty array.");
    process.exit(1);
}
const client = new WebSocket("ws://localhost:9002");

let currentTest = 0;
let passed = 0;
let failed = 0;

client.on("open", () => {
    runNextTest();
});

function runNextTest() {
    if (currentTest >= tests.length) {
        console.log("\nTest Summary:");
        console.log(`Passed: ${passed}`);
        console.log(`Failed: ${failed}`);

        client.close();
        return;
    }

    const test = tests[currentTest];

    console.log(`\nRunning test ${currentTest + 1}:`);

    client.send(JSON.stringify(test.request));
}

client.on("message", data => {
    const test = tests[currentTest];

    let response;

    try {
        response = JSON.parse(data);
    } catch (error) {
        console.log(`[FAIL] ${test.name}`);
        failed++;
        currentTest++;
        runNextTest();
        return;
    }

    const expectedStatus = test.expected.status;
    const actualStatus = response.status;

    let isPassed = false;

    if (expectedStatus === "success") {
        isPassed = actualStatus && !actualStatus.startsWith("error");
    } 
    else if (expectedStatus === "error") {
        isPassed = actualStatus && actualStatus.startsWith("error");
    }

    if (isPassed) {
        console.log(`[PASS] ${test.name}`);
        passed++;
    } else {
        console.log(`[FAIL] ${test.name}`);
        failed++;
    }

    currentTest++;
    runNextTest();
});

client.on("error", error => {
    console.error("WebSocket error:", error.message);
});
