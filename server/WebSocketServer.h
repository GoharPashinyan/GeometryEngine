#pragma once

#include <cstdint>
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include "Geometry/safe_object.h"
#include "Geometry/action/plane_action.h"
#include "Geometry/action/line_action.h"

class WebSocketServer
{
public:
    using Server = websocketpp::server<websocketpp::config::asio>;
    using MessagePtr = Server::message_ptr;
    using ConnectionHandle = websocketpp::connection_hdl;

    WebSocketServer();

    void run(uint16_t port);
    ~WebSocketServer();
private:
    Server m_server;

    SafeObject m_safeObject;
    PlaneAction m_planeAction;
    LineAction m_lineAction;
    
    void onMessage(
        ConnectionHandle hdl,
        MessagePtr message
    );
};