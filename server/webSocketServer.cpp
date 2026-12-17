#include <memory>
#include <stdexcept>

#include <nlohmann/json.hpp>
#include <iostream>

#include "geometry/kernel/point.h"
#include "geometry/kernel/plane.h"
#include "parser/parser.h"
#include "webSocketServer.h"
#include "geometry/action/action.h"
#include "geometry/action/plane_action.h"
#include "geometry/action/line_action.h"
#include "geometry/action/point_action.h"
#include "geometry/action/circle_action.h"
#include "exception/geometry_exception.h"

using Json = nlohmann::json;

Json pointToJson(const Point& point)
{
    return {
        point.getX(),
        point.getY(),
        point.getZ()
    };
}

WebSocketServer::WebSocketServer()
{
    m_server.init_asio();
    m_server.set_reuse_addr(true);

    m_server.set_message_handler([this](ConnectionHandle hdl, MessagePtr message)
        {onMessage(hdl, message);}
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
    std::cout << "Received request: " << message->get_payload() << std::endl;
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
        if (request.size() < 2)
        {
            throw nlohmann::json::type_error::create(302, "Missing or invalid action or operation code.", &request);
        }
        if (!request[0].is_number_integer() || !request[1].is_number_integer())
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Action and operation codes must be integers.");
        }

        const int actionType = request[0].get<int>();

        std::unique_ptr<Action> action;
        std::string successMessage;

        if (actionType == 0)
        {
            int operation = request[1].get<int>();
            auto m_data = Parser::parsePlane(request);// Parser-ը ստանում է ամբողջ array-ը
            
            if(operation == 0)
            {
                successMessage = "Plane created";
            }
            else
            {
                if(request.size() == 7 && !request[2].is_number_integer()) // update
                {
                    successMessage = "Plane updated";
                }
                if(request.size() == 3 && request[2].is_number_integer()) // activate and deactivate
                {
                    operation = request[2].get<int>();
                    if(operation == 2)
                    {
                        successMessage = "Plane Activated";
                    }
                    if(operation == 3)
                    {
                        successMessage = "Plane Deactivated";
                    }
                }
            }
            action = std::make_unique<PlaneAction>(m_safeObject, m_data, operation); // Ստեղծում եմ PlaneAction
            action->execute();
            if(successMessage == "Plane updated" || successMessage == "Plane created")
            {
                response = {
                    {"status", successMessage},
                    {"id", m_data.id},
                    {"plane", {
                    {"center", pointToJson(m_data.position)},
                    {"x", pointToJson(m_data.x)},
                    {"y", pointToJson(m_data.y)},
                    {"z", pointToJson(m_data.z)},
                    {"length", m_data.length}
                    }}
                };
            }
            else if(successMessage == "Plane Activated" || successMessage == "Plane Deactivated")
            {
                response = {
                    {"status", successMessage},
                    {"id", m_data.id}
                };
            }
        }
        else if (actionType == 1)
        {
            const int operation = request[1].get<int>();
            auto m_data = Parser::parseLine(request);
            m_data.id = operation;
            if(operation == 0)
            {
                successMessage = "Line created";
            }
            else 
            {
                successMessage = "Line updated";
            }
            action = std::make_unique<LineAction>(m_safeObject, m_data, operation);
            action->execute();
            response = {
                {"status", successMessage},
                {"id", m_data.id},
                {"line", {
                    {"p1", pointToJson(m_data.p1)},
                    {"p2", pointToJson(m_data.p2)}
                }}
            };
        }
        else if (actionType == 2)
        {
            const int operation = request[1].get<int>();
            auto m_data = Parser::parsePointData(request);
            m_data.id = operation;
            if(operation == 0)
            {
                successMessage = "Point created";
            }
            else 
            {
                successMessage = "Point updated";
            }
            action = std::make_unique<PointAction>(m_safeObject, m_data, operation);
            action->execute();
            response = {
                {"status", successMessage},
                {"id", m_data.id},
                {"point", {
                    {"point", {
                        m_data.x,
                        m_data.y,
                        m_data.z
                    }}
                }}
            };
        }
        else if (actionType == 3)
        {
            const int operation = request[1].get<int>();
            auto m_data = Parser::parseCircle(request);

            m_data.id = operation;

            if (operation == 0)
            {
                successMessage = "Circle created";
            }
            else
            {
                successMessage = "Circle updated";
            }

            action = std::make_unique<CircleAction>(m_safeObject, m_data, operation);
            action->execute();

            response = {
                {"status", successMessage},
                {"id", m_data.id},
                {"circle", {
                    {"center", pointToJson(m_data.center)},
                    {"radius", m_data.radius},
                    {"normal", pointToJson(m_data.normal)}
                }}
            };
        }
        else
        {
            throw std::invalid_argument("Unknown action or operation code.");
        }
    }    
    catch (const nlohmann::json::parse_error& e)
    {
        response = {
            {"status", "error"},
            {"type", "InvalidJSON"},
            {"message", e.what()}
        };
    }
    catch (const GeometryException& e) {
        response = {
            {"message", e.what()},
            {"status", "error : " + errorTypeToString(e.getErrorType())}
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
    std::cout << "Sending response: " << response.dump() << std::endl;
    m_server.send(hdl, response.dump(), websocketpp::frame::opcode::text);
}
