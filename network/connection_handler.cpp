#include "connection_handler.hpp"
#include "socket.hpp"
#include "../utils/logger.hpp"

#include <cstring>

ConnectionHandler::ConnectionHandler(Router &router)
    : m_router(router)
{
}

void ConnectionHandler::handle(int clientSocket)
{
    try
    {
        std::string requestData = readRequest(clientSocket);

        if (requestData.empty())
        {
            Socket::closeSocket(clientSocket);
            return;
        }

        HttpParser parser;
        HttpRequest request = parser.parse(requestData);

        Logger::getInstance().info(request.getMethod() + " " + request.getPath());

        HttpResponse response = m_router.route(request);
        sendResponse(clientSocket, response);
    }
    catch (const std::exception &e)
    {
        Logger::getInstance().error("Connection handler error: " + std::string(e.what()));

        HttpResponse errorResponse;
        errorResponse.setStatus(500, "Internal Server Error");
        errorResponse.setBody("Internal Server Error");
        sendResponse(clientSocket, errorResponse);
    }

    Socket::closeSocket(clientSocket);
}

std::string ConnectionHandler::readRequest(int clientSocket)
{
    std::string request;
    char buffer[BUFFER_SIZE];

    ssize_t bytesRead = Socket::recv(clientSocket, buffer, BUFFER_SIZE - 1);
    if (bytesRead > 0)
    {
        buffer[bytesRead] = '\0';
        request = buffer;
    }

    return request;
}

void ConnectionHandler::sendResponse(int clientSocket, const HttpResponse &response)
{
    std::string responseStr = response.toString();
    Socket::send(clientSocket, responseStr.c_str(), responseStr.length());
}
