#include "TcpSocket.h"
#include <iostream>

bool TcpSocket::wsaInitialized = false;

void TcpSocket::initWSA() {
    if (wsaInitialized) return;
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        std::cerr << "WSAStartup failed!\n";
    }
    wsaInitialized = true;
}

TcpSocket::TcpSocket() {
    initWSA();
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "socket() failed: " << WSAGetLastError() << "\n";
    }
}

TcpSocket::TcpSocket(SOCKET s) : sock(s) {
    initWSA();
}

TcpSocket::~TcpSocket() {
    close();
}

TcpSocket::TcpSocket(TcpSocket&& other) noexcept {
    sock = other.sock;
    other.sock = INVALID_SOCKET;
}

TcpSocket& TcpSocket::operator=(TcpSocket&& other) noexcept {
    if (this != &other) {
        close();
        sock = other.sock;
        other.sock = INVALID_SOCKET;
    }
    return *this;
}

void TcpSocket::close() {
    if (sock != INVALID_SOCKET) {
        shutdown(sock, SD_BOTH);
        closesocket(sock);
        sock = INVALID_SOCKET;
    }
}

bool TcpSocket::bindAndListen(int port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    if (bind(sock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        return false;
    }
    if (listen(sock, SOMAXCONN) == SOCKET_ERROR) {
        return false;
    }
    return true;
}

TcpSocket TcpSocket::acceptClient() {
    sockaddr_in clientAddr{};
    int len = sizeof(clientAddr);
    SOCKET clientSock = accept(sock, (sockaddr*)&clientAddr, &len);

    if (clientSock == INVALID_SOCKET)
        return TcpSocket(INVALID_SOCKET);

    return TcpSocket(clientSock);
}

bool TcpSocket::connect(const std::string& ip, int port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);

    return ::connect(sock, (sockaddr*)&addr, sizeof(addr)) != SOCKET_ERROR;
}

bool TcpSocket::sendData(const std::string& data) {
    int sent = send(sock, data.c_str(), (int)data.size(), 0);
    if (sent == SOCKET_ERROR) {
        std::cerr << "send failed: " << WSAGetLastError() << "\n";
        return false;
    }
    return true;
}

std::string TcpSocket::receiveData() {
    char buffer[2048] = {};
    int bytes = recv(sock, buffer, sizeof(buffer)-1, 0);

    if (bytes > 0) {
        buffer[bytes] = '\0';
        return std::string(buffer);
    }

    if (bytes == 0) {

        return "";
    }

    int err = WSAGetLastError();
    if (err == WSAEWOULDBLOCK) {
        return "";
    }

    return "";
}

std::string TcpSocket::getClientIp(SOCKET s) {
    sockaddr_in addr{};
    int len = sizeof(addr);
    if (getpeername(s, (sockaddr*)&addr, &len) == 0) {
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &addr.sin_addr, ip, INET_ADDRSTRLEN);
        return ip;
    }
    return "unknown";
}
