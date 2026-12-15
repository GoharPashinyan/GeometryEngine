
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");

const client = new WebSocket("ws://localhost:9002");

const json = JSON.parse(
    fs.readFileSync(path.join(__dirname, "request.json"), "utf8")
);

let currentRequest = 0;

client.on("open", () => {
    console.log("Connected to Geometry Server!");
    sendNextRequest();
});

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

function sendNextRequest() {
    if (currentRequest >= json.length) {
        console.log("All requests completed.");

        fs.writeFileSync(
            path.join(__dirname, "response.json"),
            formatJson(json)
        );

        client.close();
        return;
    }

    const request = json[currentRequest];

    const payload = JSON.stringify(request);

    if (typeof payload !== "string" || payload.length === 0) {
        console.error("Invalid or empty payload!");
        client.close();
        return;
    }

    client.send(payload);
}
client.on("message", data => {
    const response = JSON.parse(data);

    json[currentRequest] = response;

    console.log(formatJson(response));

    currentRequest++;
    sendNextRequest();
});

client.on("error", error => {
    console.log("Error:", error.message);
});

client.on("close", () => {
    console.log("Connection closed.");
});
