cmake_minimum_required(VERSION 3.10)
project(kvstore)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(kvstore
    src/main.cpp
    src/KeyValueStore.cpp
    src/Server.cpp
    src/RESP.cpp
)
