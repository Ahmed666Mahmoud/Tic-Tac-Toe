cmake_minimum_required(VERSION 3.20)
project(FCAIBoardGames LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "The graphical app uses the Windows API and must be built on Windows.")
endif()

add_executable(FCAIBoardGames WIN32
    "XO-Windows.cpp"
    "XO_Game.cpp"
    "Numerical.cpp"
    "MemoryTicTacToe.cpp"
    "Inverse.cpp"
    "Diamond.cpp"
    "SUS_Game.cpp"
    "Four_in_Row.cpp"
    "Infinity.cpp"
    "4-Word_Game.cpp"
    "5X5TicTac.cpp"
    "4 x 4 Tic-Tac-Toe.cpp"
    "Pyramid Tic-Tac-Toe.cpp"
)

target_compile_features(FCAIBoardGames PRIVATE cxx_std_17)
target_link_libraries(FCAIBoardGames PRIVATE comctl32)
