
#include "server.h"

#include <iostream>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <fcntl.h>
#include <fstream>

#define MAX_EVENTS 10
#define BUFFER_SIZE 4096

Server::Server(int port, int threads)
    : port(port), pool(threads) {}

void Server::start() {

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    bind(server_fd, (sockaddr*)&address, sizeof(address));
    listen(server_fd, 10);

    epoll_fd = epoll_create1(0);

    epoll_event ev{};
    ev.events = EPOLLIN;
    ev.data.fd = server_fd;

    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &ev);

    epoll_event events[MAX_EVENTS];

    std::cout << "Server started on port " << port << std::endl;

    while (true) {

        int n = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);

        for (int i = 0; i < n; i++) {

            if (events[i].data.fd == server_fd) {

                int client_fd = accept(server_fd, nullptr, nullptr);

                epoll_event client_event{};
                client_event.events = EPOLLIN;
                client_event.data.fd = client_fd;

                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &client_event);

            } else {

                int client_fd = events[i].data.fd;

                pool.enqueue([this, client_fd]() {
                    handle_client(client_fd);
                });

               // epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_fd, nullptr);
            }
        }
    }
}

void Server::handle_client(int client_fd) {

    char buffer[BUFFER_SIZE] = {0};

    read(client_fd, buffer, BUFFER_SIZE);

    std::string request(buffer);

    std::string file = "www/index.html";

    std::ifstream in(file);

    std::string body((std::istreambuf_iterator<char>(in)),
                     std::istreambuf_iterator<char>());

    std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: " + std::to_string(body.size()) + "\r\n"
        "\r\n" + body;

    send(client_fd, response.c_str(), response.size(), 0);

    close(client_fd);
}
