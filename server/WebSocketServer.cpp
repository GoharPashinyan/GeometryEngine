#include "WebSocketServer.h"

#include <iostream>
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

WebSocketServer::WebSocketServer()
    : m_planeAction(m_action)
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

        if (request["action"] == "PlaneAction" &&
            request["operation"] == "create")
        {
            auto data = request["data"];

            Point point(
                data["point"][0],
                data["point"][1],
                data["point"][2]
            );

            Point x(
                data["xPosition"][0],
                data["xPosition"][1],
                data["xPosition"][2]
            );

            Point y(
                data["yPosition"][0],
                data["yPosition"][1],
                data["yPosition"][2]
            );

            Point z(
                data["zPosition"][0],
                data["zPosition"][1],
                data["zPosition"][2]
            );

            double length = data["length"];

            int id = m_planeAction.create(point, x, y, z, length);

            response = {
                {"status", "success"},
                {"message", "Plane created"},
                {"id", id}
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