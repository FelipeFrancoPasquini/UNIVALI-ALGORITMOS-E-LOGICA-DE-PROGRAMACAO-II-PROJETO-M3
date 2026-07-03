cmake_minimum_required(VERSION 3.20)
project(MeuRoguelike)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/heads/master.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(MeuRoguelike
        main.cpp
        Jogador.cpp
        Masmorra.cpp
)

target_link_libraries(MeuRoguelike PRIVATE raylib)