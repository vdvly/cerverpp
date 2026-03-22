#ifndef CONNECTION_HANDLER_HPP
#define CONNECTION_HANDLER_HPP

#include "../routing/router.hpp"
#include "../http/http_parser.hpp"

class ConnectionHandler
{
public:
    explicit ConnectionHandler(Router &router);
    ~ConnectionHandler() = default;

    void handle(int clientSocket);

private:
    std::string readRequest(int clientSocket);
    void sendResponse(int clientSocket, const HttpResponse &response);

    Router &m_router;
    static constexpr size_t BUFFER_SIZE = 8192;
};

#endif // CONNECTION_HANDLER_HPP
