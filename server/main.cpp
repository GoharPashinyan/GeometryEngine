#include "WebSocketServer.h"

int main()
{
    WebSocketServer server;

    server.run(9002);

    return 0;
}