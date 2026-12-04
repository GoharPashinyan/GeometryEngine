#pragma once

#include <cstdint>
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include "Geometry/plane_action.h"

class WebSocketServer
{
public:
    using Server = websocketpp::server<websocketpp::config::asio>;
    using MessagePtr = Server::message_ptr;
    using ConnectionHandle = websocketpp::connection_hdl;

    WebSocketServer();

    void run(uint16_t port);

private:
    Server m_server;

    Action m_action;
    PlaneAction m_planeAction;

    void onMessage(
        ConnectionHandle hdl,
        MessagePtr message
    );
};