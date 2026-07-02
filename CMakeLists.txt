cmake_minimum_required(VERSION 3.20)
project(MeuRoguelike)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

# Atualizado para a branch master do Raylib e incluída a política de timestamp
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/heads/master.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

# 1. NOME_DO_ALVO deve ser idêntico em todas as chamadas. Vamos usar "MeuRoguelike".
# Adicione todos os arquivos .cpp gerados. Os arquivos .h não precisam (e não devem) ser colocados aqui.
add_executable(MeuRoguelike
        main.cpp
        Jogador.cpp
        Masmorra.cpp
)

# 2. Na hora de lincar, use o MESMO nome definido no add_executable acima.
target_link_libraries(MeuRoguelike PRIVATE raylib)

# ... (Qualquer outra lincagem de bibliotecas padrão do sistema operacional, se houver)