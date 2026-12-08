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
    try
    {
        Json request = Json::parse(message->get_payload());

        Json response;

        if (request.at("action") == "PlaneAction" &&
        request.at("operation") == "create")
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
        else if (request.at("action") == "LineAction" &&
        request.at("operation") == "create")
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
            response = {
                {"status", "error"},
                {"message", "Unknown action or operation"}
            };
        }

        m_server.send(hdl, response.dump(),
                      websocketpp::frame::opcode::text);
    }
    catch (const std::exception& e)
    {
        Json errorResponse = {
            {"status", "error"},
            {"message", e.what()}
        };

        m_server.send(hdl, errorResponse.dump(),
                      websocketpp::frame::opcode::text);
    }
}