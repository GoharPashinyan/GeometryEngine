#pragma once

#include <map>
#include <memory>

#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include "geometry/safe_object.h"

class WebSocketServer
{
private:
    using Server = websocketpp::server<websocketpp::config::asio>;
    using ConnectionHandle = websocketpp::connection_hdl;
    using MessagePtr = Server::message_ptr;
    nlohmann::json processRequest(SafeObject& m_safeObject, const nlohmann::json& request);

    Server m_server;

    std::map<ConnectionHandle,
             std::unique_ptr<SafeObject>,
             std::owner_less<ConnectionHandle>> m_safeObjects;

    void onOpen(ConnectionHandle hdl);
    void onClose(ConnectionHandle hdl);
    void onMessage(ConnectionHandle hdl, MessagePtr message);

public:
    WebSocketServer();

    void run(uint16_t port);
};