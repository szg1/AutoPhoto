cmake_minimum_required(VERSION 3.16)
project(autophoto LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(autophoto main.cpp)

target_link_libraries(autophoto PRIVATE ${OpenCV_LIBS})
