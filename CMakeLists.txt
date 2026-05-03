cmake_minimum_required(VERSION 4.2)
project(C_Game C)

set(CMAKE_C_STANDARD 11)

find_package(SDL2 REQUIRED)

add_executable(C_Game main.c)
target_include_directories(C_Game PRIVATE ${SDL2_INCLUDE_DIRS})
target_link_libraries(C_Game PRIVATE ${SDL2_LIBRARIES} m)
