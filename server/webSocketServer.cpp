#include <memory>
#include <stdexcept>
#include <csignal>
#include <iostream>

#include <nlohmann/json.hpp>
#include <optional>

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
#include "geometry/action/delete_action.h"
#include "geometry/action/extrude_action.h"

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

    m_server.set_open_handler([this](ConnectionHandle hdl){onOpen(hdl);});

    m_server.set_close_handler([this](ConnectionHandle hdl){onClose(hdl);});

    m_server.set_message_handler([this](ConnectionHandle hdl, MessagePtr message){onMessage(hdl, message);});
}

void WebSocketServer::onOpen(ConnectionHandle hdl)
{
    m_safeObjects.emplace(hdl, std::make_unique<SafeObject>());
}

void WebSocketServer::onClose(ConnectionHandle hdl)
{
    m_safeObjects.erase(hdl);
}

void WebSocketServer::run(uint16_t port)
{
    m_server.listen(port);
    m_server.start_accept();
    // Handle Ctrl+C and termination signals
    websocketpp::lib::asio::signal_set signals(m_server.get_io_service(), SIGINT, SIGTERM);

    signals.async_wait(
        [this](const websocketpp::lib::error_code& ec, int)
        {
            if (!ec)
            {
                m_server.stop();
            }
        }
    );
    m_server.run();
    std::cout << "Server stopped successfully." << std::endl;
}

void WebSocketServer::onMessage(ConnectionHandle hdl, MessagePtr message)
{
    Json response;
    try
    {
        SafeObject& m_safeObject = *m_safeObjects.at(hdl);

        const std::string payload = message->get_payload();
        Json request = Json::parse(payload);
        if (!request.is_array())
        {
            throw GeometryException(ErrorType::InvalidRequestFormat,"Request must be a JSON array.");
        }
        if (request.size() < 2)
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Missing action or operation code.");
        }
        if (!request[0].is_number_integer() || (request[0] != 4 && request[0] != 5 && !request[1].is_number_integer()))
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "The operation and action codes must be written and be integers.");
        }
        response = processRequest(m_safeObject, request);
    }
    catch (const nlohmann::json::parse_error& e)
    {
        response = {
            {"status", "error"},
            {"type", "InvalidJSON"},
            {"message", e.what()}
        };
    }
    catch (const Json::exception& e)
    {
        response = {
            {"status", "error : JSONException"},
            {"message", e.what()}
        };
    }
    catch (const GeometryException& e)
    {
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

    std::cout << "Sending response: " << response.dump() << std::endl;
    m_server.send(hdl, response.dump(), websocketpp::frame::opcode::text);
}

Json WebSocketServer::processRequest(SafeObject& m_safeObject, const Json& request)
{
    Json response;
    const int actionType = request[0].get<int>();

    std::unique_ptr<Action> action;
    std::string successMessage;
    if (actionType == 0)
    {
        int operation = -1;
        int planeId = 0;
        std::optional<Parser::PlaneData> m_data;
        // Create
        if (request.size() == 7)
        {
            int planeId = request[1].get<int>();
            if (planeId == 0)
            {
                operation = 0;
                successMessage = "Plane created";
            }
            else
                throw GeometryException(ErrorType::InvalidRequestFormat, "Invalid plane creation operation.");

            m_data = Parser::parsePlane(request);
            m_data->id = planeId;
        }
        // Activate or Deactivate
        else if (request.size() == 3)
        {
            if (!request[2].is_number_integer() || (request[2].get<double>() != -2 && request[2].get<double>() != -3))
                throw GeometryException(ErrorType::InvalidRequestFormat, "Invalid plane operation.");
            planeId = request[1].get<int>();
            operation = request[2].get<int>();
            m_data = Parser::PlaneData(planeId);

            if (operation == -2) successMessage = "Plane activated";
            else successMessage = "Plane deactivated";
        }
        else    
            throw GeometryException(ErrorType::InvalidRequestFormat, "Invalid plane request format.");

        action = std::make_unique<PlaneAction>(m_safeObject, *m_data, operation);
        action->execute();
        // Create
        if (operation == 0)
        {
            response = {
                {"id", m_data->id},
                {"plane", {
                    {"center", pointToJson(m_data->position)},
                    {"x", pointToJson(m_data->x)},
                    {"y", pointToJson(m_data->y)},
                    {"z", pointToJson(m_data->z)},
                    {"length", m_data->length}
                }},
                {"status", successMessage}
            };
        }
        // Activate
        else if (operation == -2)
        {
            response = {
                {"id", planeId},
                {"objects", {
                    {"line", m_safeObject.getPlaneLineIds(planeId)},
                    {"circle", m_safeObject.getPlaneCircleIds(planeId)},
                    {"point", m_safeObject.getPlanePointIds(planeId)}
                }},
                {"status", successMessage}
            };
        }
        // Deactivate
        else if (operation == -3)
        {
            response = {
                {"id", planeId},
                {"status", successMessage}
            };
        }
    }
    else if (actionType == 1)
    {
        const int operation = request[1].get<int>();
        auto m_data = Parser::parseLine(request);

        m_data.id = operation;
        if (operation == 0) successMessage = "Line created";
        else successMessage = "Line updated";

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
        if (operation == 0) successMessage = "Point created";
        else successMessage = "Point updated";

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
        if (operation == 0) successMessage = "Circle created";
        else successMessage = "Circle updated";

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
    else if (actionType == 4)
    {
        auto m_data = Parser::parseDelete(request);

        action = std::make_unique<DeleteAction>(m_safeObject, m_data);
        action->execute();

        response = {
            {"status", "Objects deleted"},
            {"ids", m_data.ids},
        };
    }
   else if (actionType == 5)
    {
        successMessage = "Extrude completed";
        
        auto m_data = Parser::parseExtrude(request);
        action = std::make_unique<ExtrudeAction>(m_safeObject, m_data);
        action->execute();

        response = {
            {"status", successMessage},
            {"solid", Parser::solidToJson(m_data)}
        };
    }
    else throw std::invalid_argument("Unknown action or operation code.");
    return response;
}