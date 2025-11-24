cmake_minimum_required(VERSION 3.20)
project(quoteserva)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -mconsole")

add_executable(server
        server.cpp
        TcpSocket.cpp
        QuoteGenerator.cpp
)

add_executable(client
        client.cpp
        TcpSocket.cpp
        QuoteGenerator.cpp
)

target_link_libraries(server Ws2_32)
target_link_libraries(client Ws2_32)
