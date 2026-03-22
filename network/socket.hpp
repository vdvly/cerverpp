#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <string>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
using SocketHandle = SOCKET;
#define INVALID_SOCKET_VALUE INVALID_SOCKET
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using SocketHandle = int;
#define INVALID_SOCKET_VALUE -1
#endif

class Socket
{
public:
    Socket();
    explicit Socket(SocketHandle handle);
    ~Socket();

    Socket(const Socket &) = delete;
    Socket &operator=(const Socket &) = delete;
    Socket(Socket &&other) noexcept;
    Socket &operator=(Socket &&other) noexcept;

    void create();
    void bind(const std::string &host, int port);
    void listen(int backlog = 128);
    int accept();
    void close();

    bool isValid() const;
    SocketHandle getHandle() const;

    static void initializeWinsock();
    static void cleanupWinsock();

    static ssize_t send(SocketHandle socket, const char *data, size_t length);
    static ssize_t recv(SocketHandle socket, char *buffer, size_t length);
    static void closeSocket(SocketHandle socket);

private:
    SocketHandle m_socket{INVALID_SOCKET_VALUE};
    static bool s_winsockInitialized;
};

#endif // SOCKET_HPP
