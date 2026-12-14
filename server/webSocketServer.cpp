#include <memory>
#include <stdexcept>

#include <nlohmann/json.hpp>

#include "parser/parser.h"
#include "webSocketServer.h"
#include "geometry/action/action.h"
#include "geometry/action/plane_action.h"
#include "geometry/action/line_action.h"
#include "geometry/action/point_action.h"
#include "exception/geometry_exception.h"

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

void WebSocketServer::onMessage(ConnectionHandle hdl, MessagePtr message)
{
    Json response;
    try
    {
        const std::string payload = message->get_payload(); // 1. Ստանում ենք JSON տեքստը

        Json request = Json::parse(payload);  // 2. JSON տեքստը դարձնում ենք JSON array

        if (!request.is_array()) // 3. Ստուգում ենք՝ արդյոք ստացված տվյալը array է
        {
            throw nlohmann::json::type_error::create(302, "Request must be a JSON array.", &request);
        }
        // 4. Ստուգում ենք Action-ի և Operation-ի կոդերը
        if (request.size() < 2 || !request[0].is_number_integer() || !request[1].is_number_integer())
        {
            throw nlohmann::json::type_error::create(302, "Missing or invalid action or operation code.", &request);
        }
        if (!request[0].is_number_integer() || !request[1].is_number_integer())
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Action and operation codes must be integers.");
        }

        const int actionType = request[0].get<int>();
        const int operation = request[1].get<int>();

        std::unique_ptr<Action> action;
        std::string successMessage;

        // 5. Որոշում ենք՝ որ Action-ն է անհրաժեշտ
        if (actionType == 0 && operation == 0)
        {
            auto data = Parser::parsePlane(request);// Parser-ը ստանում է ամբողջ array-ը

            action = std::make_unique<PlaneAction>(m_safeObject, data);// Ստեղծում եմ PlaneAction
            successMessage = "Plane created";
        }
        else if(actionType == 1 && operation == 0)
        {
            auto data = Parser::parseLine(request);

            action = std::make_unique<LineAction>(m_safeObject, data);// Ստեղծում եմ LineAction
            successMessage = "Line created";
        }
        else
        {
            throw std::invalid_argument("Unknown action or operation code.");
        }
        int id = action->execute(); // 6. Կատարում ենք Action-ը

        // 7. Պատրաստում ենք հաջող պատասխանը
        response = {
            {"status", successMessage},
            {"id", id}
            //պետք ա հետ պատասխանն էլ ստեղ ավելացնեմ
        };
    }    
    catch (const nlohmann::json::parse_error& e)
    {
        response = {
            {"status", "error"},
            {"type", "InvalidJSON"},
            {"message", e.what()}
        };
    }
    catch (const GeometryException& e)
    {
        response = {
            {"status", "error"},
            {"type", static_cast<int>(e.getErrorType())},
            {"message", e.what()}
        };
    }
    catch (const std::exception& e)
    {
        response = {
            {"status", "error"},
            {"message", e.what()}
        };
    }
    // 9. Ուղարկում ենք պատասխանը Client-ին
    m_server.send(hdl, response.dump(), websocketpp::frame::opcode::text);
}
