#pragma once

#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include "geometry/safe_object.h"

class WebSocketServer
{
private:
    using Server = websocketpp::server<websocketpp::config::asio>;
    using ConnectionHandle = websocketpp::connection_hdl;
    using MessagePtr = Server::message_ptr;

    Server m_server;

    SafeObject m_safeObject;

    void onMessage(ConnectionHandle hdl, MessagePtr message);

public:
    WebSocketServer();

    void run(uint16_t port);
};