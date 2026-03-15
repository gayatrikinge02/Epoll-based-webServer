cmake_minimum_required(VERSION 3.10)

project(SimpleCppEpollServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(server
    main.cpp
    server.cpp
    threadpool.cpp
)

target_link_libraries(server pthread)