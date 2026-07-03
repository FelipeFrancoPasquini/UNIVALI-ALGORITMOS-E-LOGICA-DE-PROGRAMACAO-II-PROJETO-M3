#include "raylib.h"
#include "Jogador.h"
#include "Masmorra.h"

void configurar_janela_do_jogo() {
    InitWindow(800, 600, "RogueLike");
    int monitor_jogo = GetCurrentMonitor();
    SetWindowSize(GetMonitorWidth(monitor_jogo), GetMonitorHeight(monitor_jogo));
    ToggleFullscreen();
    SetTargetFPS(60);
}

void atualizar_logica_global(Jogador& jogador, Masmorra& mapa) {
    float tempo_decorrido = GetFrameTime(); //Grava a fração de segundo que se passou desde o último frame.

    jogador.processar_movimento(tempo_decorrido); //Atualiza a coordenada do jogador multiplicando velocidade * tempo.

    mapa.verificar_colisoes_e_transicoes(jogador); //Verifica se o jogador bateu na parede ou entrou em um portal.
}

void renderizar_tela(const Jogador& jogador, const Masmorra& mapa) {
    BeginDrawing(); //Abre a comunicação com GPU.

    ClearBackground(BLACK); //Apaga o frame anterior deixando a tela preta.

    //Renderiza os elementos em camadas do fundo para frente.
    mapa.desenhar_cenario_sala();       //Camada inferior: Chão e Paredes.
    jogador.desenhar_jogador();         //Camada média:    Jogador pisando no chão.
    mapa.desenhar_interface_minimapa(); //Camada superior: HUD e menus acima de tudo.

    EndDrawing(); //Finaliza a comunicação com GPU e envia ao monitor.
}

int main() {
    configurar_janela_do_jogo(); //Configura interface gráfica.

    //Declaração das entidades.
    Jogador jogador;
    jogador.posicao_centro = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    Masmorra mapa;
    mapa.inicializar_estado();

    //Loop principal.
    while (!WindowShouldClose()) {
        atualizar_logica_global(jogador, mapa);
        renderizar_tela(jogador, mapa);
    }

    CloseWindow();    //Fecha janela e limpa memória.

    return 0;
}