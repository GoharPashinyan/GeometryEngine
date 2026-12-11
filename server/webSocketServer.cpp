
#include "webSocketServer.h"

#include <iostream>
#include <memory>
#include <stdexcept>

#include <nlohmann/json.hpp>

#include "parser/parser.h"

#include "geometry/action/action.h"
#include "geometry/action/plane_action.h"

using Json = nlohmann::json;

WebSocketServer::WebSocketServer()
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
    m_server.listen(port);
    m_server.start_accept();
    m_server.run();
}

void WebSocketServer::onMessage(
    ConnectionHandle hdl,
    MessagePtr message
)
{
    Json response;

    try
    {
        // 1. Ստանում ենք JSON տեքստը
        const std::string payload = message->get_payload();

        // 2. JSON տեքստը դարձնում ենք JSON array
        Json request = Json::parse(payload);

        // 3. Ստուգում ենք՝ արդյոք ստացված տվյալը array է
        if (!request.is_array())
        {
            throw std::invalid_argument(
                "Request must be a JSON array."
            );
        }

        // 4. Ստուգում ենք Action-ի և Operation-ի կոդերը
        if (request.size() < 2 ||
            !request[0].is_number_integer() ||
            !request[1].is_number_integer())
        {
            throw std::invalid_argument(
                "Missing or invalid action or operation code."
            );
        }

        const int actionType = request[0].get<int>();
        const int operation = request[1].get<int>();

        std::unique_ptr<Action> action;
        std::string successMessage;

        // 5. Որոշում ենք՝ որ Action-ն է անհրաժեշտ
        if (actionType == 0 && operation == 0)
        {
            // Parser-ը ստանում է ամբողջ array-ը
            auto data = Parser::parsePlane(request);

            // Ստեղծում ենք PlaneAction
            action = std::make_unique<PlaneAction>(
                m_safeObject,
                data
            );

            successMessage = "Plane created";
        }
        else
        {
            throw std::invalid_argument(
                "Unknown action or operation code."
            );
        }

        // 6. Կատարում ենք Action-ը
        int id = action->execute();

        // 7. Պատրաստում ենք հաջող պատասխանը
        response = {
            {"status", "success"},
            {"message", successMessage},
            {"id", id}
        };
    }
    catch (const std::exception& e)
    {
        // 8. Սխալի դեպքում պատրաստում ենք error պատասխանը
        response = {
            {"status", "error"},
            {"message", e.what()}
        };
    }

    // 9. Ուղարկում ենք պատասխանը Client-ին
    m_server.send(
        hdl,
        response.dump(),
        websocketpp::frame::opcode::text
    );
}
