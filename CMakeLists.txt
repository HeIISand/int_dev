cmake_minimum_required(VERSION 3.20)
project(int_dev LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Threads REQUIRED)

add_executable(file_storing_service file-storing-service/main.cpp)
target_link_libraries(file_storing_service PRIVATE Threads::Threads)

add_executable(build_service build-service/main.cpp)
target_link_libraries(build_service PRIVATE Threads::Threads)

add_executable(api_gateway api-gateway/main.cpp)
target_link_libraries(api_gateway PRIVATE Threads::Threads)
