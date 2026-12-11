cmake_minimum_required(VERSION 3.16)
project(GameFramework LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(GameGUI WIN32
    gui.cpp
    "Numerical Tic-Tac-Toe.cpp"
    Numerical_AI.cpp
    PyramidTicTacToe.cpp
    TicTacToe.cpp
    Infinity_Game.cpp
)
target_link_libraries(GameGUI PRIVATE Qt6::Widgets)