const WebSocket = require("ws");
const fs = require("fs");
const path = require("path");

const client = new WebSocket("ws://localhost:9002");

client.on("open", () => {
    console.log("Connected to Geometry Server!");

    const request = JSON.parse(
        fs.readFileSync(path.join(__dirname, "request.json"), "utf8")
    );

    client.send(JSON.stringify(request));
});

client.on("message", data => {
    console.log("Server response:");
    console.log(JSON.stringify(JSON.parse(data), null, 4));

    client.close();
});

client.on("error", error => {
    console.log("Error:", error.message);
});