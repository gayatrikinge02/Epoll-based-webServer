
Simple Multithreaded C++ Epoll Web Server

Build:
g++ main.cpp server.cpp threadpool.cpp -pthread -o server

Run:
./server

Open in browser:
http://localhost:8080

Architecture:
Client -> Socket -> epoll -> ThreadPool -> handle_client -> HTTP response

Features:
- TCP socket server
- epoll event loop
- thread pool
- simple HTTP GET handling
- static file serving
