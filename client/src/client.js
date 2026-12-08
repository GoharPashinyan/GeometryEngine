
const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");

const client = new WebSocket("ws://localhost:9002");

const requests = JSON.parse(
    fs.readFileSync(path.join(__dirname, "request.json"), "utf8")
);

let currentRequest = 0;

client.on("open", () => {
    console.log("Connected to Geometry Server!");
    sendNextRequest();
});

function sendNextRequest() {
    if (currentRequest >= requests.length) {
        console.log("All requests completed.");
        client.close();
        return;
    }

    const request = requests[currentRequest];

    console.log(`Sending request ${currentRequest + 1}...`);
    console.log("Request object:", request);

    // Convert JavaScript object to JSON string
    const payload = JSON.stringify(request);

    if (typeof payload !== "string" || payload.length === 0) {
        console.error("Invalid or empty payload!");
        client.close();
        return;
    }

    client.send(payload);
}

client.on("message", data => {
    console.log("Server response:");
    console.log(JSON.stringify(JSON.parse(data), null, 4));

    currentRequest++;
    sendNextRequest();
});

client.on("error", error => {
    console.log("Error:", error.message);
});

client.on("close", () => {
    console.log("Connection closed.");
});
