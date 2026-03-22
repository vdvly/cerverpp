#include "socket.hpp"
#include "../utils/logger.hpp"

#include <stdexcept>
#include <cstring>

bool Socket::s_winsockInitialized = false;

Socket::Socket()
{
#ifdef _WIN32
    initializeWinsock();
#endif
}

Socket::Socket(SocketHandle handle) : m_socket(handle)
{
#ifdef _WIN32
    initializeWinsock();
#endif
}

Socket::~Socket()
{
    close();
}

Socket::Socket(Socket &&other) noexcept : m_socket(other.m_socket)
{
    other.m_socket = INVALID_SOCKET_VALUE;
}

Socket &Socket::operator=(Socket &&other) noexcept
{
    if (this != &other)
    {
        close();
        m_socket = other.m_socket;
        other.m_socket = INVALID_SOCKET_VALUE;
    }
    return *this;
}

void Socket::initializeWinsock()
{
#ifdef _WIN32
    if (!s_winsockInitialized)
    {
        WSADATA wsaData;
        int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
        if (result != 0)
        {
            throw std::runtime_error("WSAStartup failed: " + std::to_string(result));
        }
        s_winsockInitialized = true;
    }
#endif
}

void Socket::cleanupWinsock()
{
#ifdef _WIN32
    if (s_winsockInitialized)
    {
        WSACleanup();
        s_winsockInitialized = false;
    }
#endif
}

void Socket::create()
{
    m_socket = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_socket == INVALID_SOCKET_VALUE)
    {
        throw std::runtime_error("Failed to create socket");
    }

    int opt = 1;
#ifdef _WIN32
    setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));
#else
    setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif
}

void Socket::bind(const std::string &host, int port)
{
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<uint16_t>(port));

    if (host == "0.0.0.0")
    {
        address.sin_addr.s_addr = INADDR_ANY;
    }
    else
    {
        inet_pton(AF_INET, host.c_str(), &address.sin_addr);
    }

    if (::bind(m_socket, reinterpret_cast<sockaddr *>(&address), sizeof(address)) < 0)
    {
        throw std::runtime_error("Failed to bind socket to " + host + ":" + std::to_string(port));
    }
}

void Socket::listen(int backlog)
{
    if (::listen(m_socket, backlog) < 0)
    {
        throw std::runtime_error("Failed to listen on socket");
    }
}

int Socket::accept()
{
    sockaddr_in clientAddr{};
    socklen_t clientLen = sizeof(clientAddr);

#ifdef _WIN32
    SocketHandle clientSocket = ::accept(m_socket, reinterpret_cast<sockaddr *>(&clientAddr), &clientLen);
#else
    SocketHandle clientSocket = ::accept(m_socket, reinterpret_cast<sockaddr *>(&clientAddr), &clientLen);
#endif

    if (clientSocket == INVALID_SOCKET_VALUE)
    {
        return -1;
    }

    return static_cast<int>(clientSocket);
}

void Socket::close()
{
    if (m_socket != INVALID_SOCKET_VALUE)
    {
#ifdef _WIN32
        closesocket(m_socket);
#else
        ::close(m_socket);
#endif
        m_socket = INVALID_SOCKET_VALUE;
    }
}

bool Socket::isValid() const
{
    return m_socket != INVALID_SOCKET_VALUE;
}

SocketHandle Socket::getHandle() const
{
    return m_socket;
}

ssize_t Socket::send(SocketHandle socket, const char *data, size_t length)
{
#ifdef _WIN32
    return ::send(socket, data, static_cast<int>(length), 0);
#else
    return ::send(socket, data, length, 0);
#endif
}

ssize_t Socket::recv(SocketHandle socket, char *buffer, size_t length)
{
#ifdef _WIN32
    return ::recv(socket, buffer, static_cast<int>(length), 0);
#else
    return ::recv(socket, buffer, length, 0);
#endif
}

void Socket::closeSocket(SocketHandle socket)
{
#ifdef _WIN32
    closesocket(socket);
#else
    ::close(socket);
#endif
}
