#pragma once
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#pragma comment(lib, "Ws2_32.lib")

class TcpSocket {
public:
    TcpSocket();
    explicit TcpSocket(SOCKET s);
    ~TcpSocket();

    TcpSocket(const TcpSocket&) = delete;
    TcpSocket& operator=(const TcpSocket&) = delete;

    TcpSocket(TcpSocket&& other) noexcept;
    TcpSocket& operator=(TcpSocket&& other) noexcept;

    bool bindAndListen(int port = 8080);
    TcpSocket acceptClient();

    bool connect(const std::string& ip = "127.0.0.1", int port = 8080);

    bool sendData(const std::string& data);
    std::string receiveData();
    void close();

    bool isValid() const { return sock != INVALID_SOCKET; }
    SOCKET getHandle() const { return sock; }

    static std::string getClientIp(SOCKET s);

private:
    SOCKET sock = INVALID_SOCKET;

    static bool wsaInitialized;
    static void initWSA();
};
