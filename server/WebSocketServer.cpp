#include "WebSocketServer.h"

#include <iostream>
#include <nlohmann/json.hpp>
#include <Geometry/plane.h>
#include <Geometry/line.h>
#include "parser/parser.h"

using Json = nlohmann::json;

WebSocketServer::~WebSocketServer() = default;
WebSocketServer::WebSocketServer()
    : m_planeAction(m_safeObject), m_lineAction(m_safeObject)
{
    m_server.init_asio();

    m_server.set_reuse_addr(true);

    m_server.set_message_handler(
        [this](ConnectionHandle hdl, MessagePtr message)
        {
            onMessage(hdl, message);
        }
    );
}

void WebSocketServer::run(uint16_t port)
{
    try
    {
        m_server.listen(port);
        m_server.start_accept();

        std::cout << "WebSocket Server started on port "
                  << port << std::endl;

        m_server.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Server error: "
                  << e.what() << std::endl;
    }
}


void WebSocketServer::onMessage(
    ConnectionHandle hdl,
    MessagePtr message
)
{
    Json response;
    Json request;

    try
    {
        std::string payload = message->get_payload();

        std::cout << "Received payload: [" << payload << "]" << std::endl;
        // Step 1: Parse JSON
        request = Json::parse(payload);
        // Step 2: Validate request structure
        if (!request.is_object())
        {
            throw std::invalid_argument(
                "Request must be a JSON object."
            );
        }

        if (!request.contains("action") ||
            !request.at("action").is_string())
        {
            throw std::invalid_argument(
                "Missing or invalid action field."
            );
        }

        if (!request.contains("operation") ||
            !request.at("operation").is_string())
        {
            throw std::invalid_argument(
                "Missing or invalid operation field."
            );
        }

        const std::string action = request.at("action");
        const std::string operation = request.at("operation");

        // Step 3: Execute action
        if (action == "PlaneAction" && operation == "create")
        {
            auto data = Parser::parsePlane(request);

            int id = m_planeAction.create(
                data.point,
                data.x,
                data.y,
                data.z,
                data.length
            );

            response = {
                {"status", "success"},
                {"message", "Plane created"},
                {"id", id}
            };
        }
        else if (action == "LineAction" && operation == "create")
        {
            auto data = Parser::parseLine(request);

            int id = m_lineAction.create(
                data.planeId,
                data.p1,
                data.p2
            );

            response = {
                {"status", "success"},
                {"message", "Line created"},
                {"id", id},
                {"planeId", data.planeId}
            };
        }
        else
        {
            throw std::invalid_argument(
                "Unknown action or operation."
            );
        }

        // Step 4: Add requestId to response if available
        if (request.contains("requestId"))
        {
            response["requestId"] = request["requestId"];
        }
    }
    catch (const std::exception& e)
    {
        response = {
            {"status", "error"},
            {"message", e.what()}
        };

        // Preserve requestId even when validation fails
        if (request.is_object() && request.contains("requestId"))
        {
            response["requestId"] = request["requestId"];
        }
    }

    // Step 5: Send response
    try
    {
        m_server.send(
            hdl,
            response.dump(),
            websocketpp::frame::opcode::text
        );
    }
    catch (const std::exception& e)
    {
        std::cerr << "Failed to send response: "
                  << e.what() << std::endl;
    }
}
