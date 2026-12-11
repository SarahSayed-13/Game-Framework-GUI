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
        5x5Tic-Tac-Toe.cpp
        WordTic-Tac-Toe.cpp
        Memory_Game.cpp
        XO_Game.cpp
        Diamond_Game.cpp
        Misere_Game.cpp
        SUS_Game.cpp
        FourInRow.cpp
        BoardGame_Framework.h
        WordTic-Tac-Toe.h
        Memory_Game.h
        5x5Tic-Tac-Toe.h
        XO_Game.h
        Diamond_Game.h
        Misere_Game.h
        SUS_Game.h
        FourInRow.h
)
target_link_libraries(GameGUI PRIVATE Qt6::Widgets)
configure_file(dic.txt ${CMAKE_CURRENT_BINARY_DIR}/dic.txt COPYONLY)