#ifndef SERVER_HPP
#define SERVER_HPP

#include "../network/socket.hpp"
#include "../network/connection_handler.hpp"
#include "../routing/router.hpp"
#include "../threading/thread_pool.hpp"
#include "../utils/config.hpp"

#include <atomic>
#include <memory>

class Server
{
public:
    explicit Server(const Config &config);
    ~Server();

    void start();
    void stop();

    Router &getRouter();
    const Config &getConfig() const;

private:
    void acceptConnections();

    Config m_config;
    std::unique_ptr<Socket> m_socket;
    std::unique_ptr<ThreadPool> m_threadPool;
    std::unique_ptr<ConnectionHandler> m_connectionHandler;
    Router m_router;
    std::atomic<bool> m_running{false};
    std::thread m_acceptThread;
};

#endif // SERVER_HPP
