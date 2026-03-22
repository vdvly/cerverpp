#include "server.hpp"
#include "../utils/logger.hpp"

#include <stdexcept>

Server::Server(const Config &config)
    : m_config(config), m_socket(std::make_unique<Socket>()), m_threadPool(std::make_unique<ThreadPool>(config.threadPoolSize)), m_connectionHandler(std::make_unique<ConnectionHandler>(m_router))
{
    Logger::getInstance().info("Server initialized with " + std::to_string(config.threadPoolSize) + " threads");
}

Server::~Server()
{
    stop();
}

void Server::start()
{
    if (m_running)
    {
        Logger::getInstance().warning("Server already running");
        return;
    }

    m_socket->create();
    m_socket->bind(m_config.host, m_config.port);
    m_socket->listen();

    m_running = true;
    m_acceptThread = std::thread(&Server::acceptConnections, this);

    Logger::getInstance().info("Server started on " + m_config.host + ":" + std::to_string(m_config.port));
}

void Server::stop()
{
    if (!m_running)
    {
        return;
    }

    m_running = false;
    m_socket->close();

    if (m_acceptThread.joinable())
    {
        m_acceptThread.join();
    }

    m_threadPool->shutdown();
    Logger::getInstance().info("Server stopped");
}

void Server::acceptConnections()
{
    while (m_running)
    {
        try
        {
            int clientSocket = m_socket->accept();
            if (clientSocket >= 0)
            {
                m_threadPool->enqueue([this, clientSocket]()
                                      { m_connectionHandler->handle(clientSocket); });
            }
        }
        catch (const std::exception &e)
        {
            if (m_running)
            {
                Logger::getInstance().error("Accept error: " + std::string(e.what()));
            }
        }
    }
}

Router &Server::getRouter()
{
    return m_router;
}

const Config &Server::getConfig() const
{
    return m_config;
}
