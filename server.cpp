#include "TcpSocket.h"
#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <windows.h>
#include "QuoteGenerator.h"

std::string getTime() {
    auto t = std::time(nullptr);
    char buf[100];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return buf;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    TcpSocket server;
    if (!server.bindAndListen(8080)) {
        std::cout << "Не запустился!\n";
        return 1;
    }
    std::cout << "[" << getTime() << "] Сервер запущен на 127.0.0.1:8080\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    while (true) {
        TcpSocket client = server.acceptClient();
        if (!client.isValid()) {
            continue;
        }

        std::string ip = TcpSocket::getClientIp(client.getHandle());

        std::thread([client = std::move(client), ip]() mutable {
            std::cout << "[" << getTime() << "] Подключение: " << ip << "\n";

            while (true) {
                char buf[128] = {};
                int bytes = recv(client.getHandle(), buf, sizeof(buf), 0);

                if (bytes <= 0) {
                    std::cout << "[" << getTime() << "] Клиент " << ip << " отключился\n";
                    break;
                }

                std::string quote = QuoteGenerator::get() + "\r\n";

                send(client.getHandle(), quote.c_str(), (int)quote.size(), 0);

                std::cout << "[" << getTime() << "] Отправлено: " << quote.substr(0, quote.size()-2) << "\n";
            }
            client.close();
        }).detach();
    }
    return 0;
}