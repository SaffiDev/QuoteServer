//
// Created by Daria on 24.11.2025.
//
#include "TcpSocket.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <windows.h>

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    TcpSocket client;
    if (!client.connect("127.0.0.1", 8080)) {
        std::cout << "Сервер не запущен!\n";
        return 1;
    }

    std::cout << "Подключено! Жми Enter для вывода  цитаты, q — выход\n";

    std::string input;
    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, input);

        if (input == "q" || input == "Q") break;

        client.sendData("GET\n");

        std::string quote = client.receiveData();
        if (quote.empty()) {
            std::cout << "   Сервер отвалился...\n";
            break;
        }

        while (!quote.empty() && (quote.back() == '\n' || quote.back() == '\r'))
            quote.pop_back();

        std::cout << "   " << quote << "\n";
    }

    return 0;
}