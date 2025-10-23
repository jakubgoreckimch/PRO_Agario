cmake_minimum_required(VERSION 3.10)
project(PRO_Agario)

set(CMAKE_CXX_STANDARD 17)
include_directories(include)

add_executable(PRO_Agario
    src/main.cpp
    src/game.cpp
    src/player.cpp
    src/ball.cpp
)

target_link_libraries(PRO_Agario PRIVATE 
                                    sfml-graphics 
                                    sfml-window 
                                    sfml-system 
                                    sfml-audio)

file(COPY fonts DESTINATION ${CMAKE_BINARY_DIR})
