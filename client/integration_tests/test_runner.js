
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

const responses = [];

function formatJson(value, indent = 0) {
    const spaces = " ".repeat(indent);

    if (Array.isArray(value)) {
        return `[${value.map(item => formatJson(item, indent)).join(", ")}]`;
    }

    if (value !== null && typeof value === "object") {
        const entries = Object.entries(value);

        if (entries.length === 0) return "{}";

        const formatted = entries.map(([key, val]) =>
            `${" ".repeat(indent + 4)}${JSON.stringify(key)}: ${formatJson(val, indent + 4)}`
        );

        return `{\n${formatted.join(",\n")}\n${spaces}}`;
    }

    return JSON.stringify(value);
}

client.on("open", () => {
    console.log("Connected to Geometry Server!");
    runNextTest();
});

function runNextTest() {
    if (currentTest >= tests.length) {
        console.log("\nTest Summary:");
        console.log(`Passed: ${passed}`);
        console.log(`Failed: ${failed}`);

        fs.writeFileSync(
            path.join(__dirname, "data.json"),
            formatJson(responses)
        );

        console.log("\nResponses saved to data.json");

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

    responses.push(response);

    currentTest++;
    runNextTest();
});

client.on("error", error => {
    console.error("WebSocket error:", error.message);
});

client.on("close", () => {
    console.log("Connection closed.");
});
