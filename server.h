
#pragma once
#include "threadpool.h"

class Server {
public:
    Server(int port, int threads);
    void start();

private:
    int port;
    int server_fd;
    int epoll_fd;

    ThreadPool pool;

    void handle_client(int client_fd);
};
