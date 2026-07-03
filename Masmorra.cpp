#include "Masmorra.h"

void Masmorra::inicializar_estado() {
    indice_sala_x = 0;
    indice_sala_y = 0;

    for (int eixo_y = 0; eixo_y < TAMANHO_MATRIZ_SALAS; eixo_y++) {
        for (int eixo_x = 0; eixo_x < TAMANHO_MATRIZ_SALAS; eixo_x++) {
            matriz_salas_descobertas[eixo_y][eixo_x] = false;
        }
    }
    matriz_salas_descobertas[0][0] = true;
}

void Masmorra::verificar_colisoes_e_transicoes(Jogador& jogador) {
    const float largura_tela = static_cast<float>(GetScreenWidth());
    const float altura_tela = static_cast<float>(GetScreenHeight());
    const float meio_tela_x = largura_tela * 0.5f;
    const float meio_tela_y = altura_tela * 0.5f;
    const float metade_porta = LARGURA_PORTA * 0.5f;

    Rectangle caixa_jogador = jogador.obter_caixa_de_colisao();

    // Cacheamento dos limites da porta para evitar recálculos booleanos
    const float limite_porta_esq = meio_tela_x - metade_porta;
    const float limite_porta_dir = meio_tela_x + metade_porta;
    const float limite_porta_sup = meio_tela_y - metade_porta;
    const float limite_porta_inf = meio_tela_y + metade_porta;

    bool esta_na_porta_vertical = (caixa_jogador.x > limite_porta_esq) &&
                                  (caixa_jogador.x + caixa_jogador.width < limite_porta_dir);

    bool esta_na_porta_horizontal = (caixa_jogador.y > limite_porta_sup) &&
                                    (caixa_jogador.y + caixa_jogador.height < limite_porta_inf);

    // --- RESOLUÇÃO DE COLISÃO OESTE (ESQUERDA) ---
    if (caixa_jogador.x < ESPESSURA_PAREDE) {
        if (indice_sala_x > 0 && esta_na_porta_horizontal) {
            indice_sala_x--;
            jogador.posicao_centro.x = largura_tela - ESPESSURA_PAREDE - jogador.tamanho_aresta;
            matriz_salas_descobertas[indice_sala_y][indice_sala_x] = true;
        } else {
            jogador.posicao_centro.x = ESPESSURA_PAREDE + (jogador.tamanho_aresta * 0.5f);
        }
    }
    // --- RESOLUÇÃO DE COLISÃO LESTE (DIREITA) ---
    else if (caixa_jogador.x + caixa_jogador.width > largura_tela - ESPESSURA_PAREDE) {
        if (indice_sala_x < TAMANHO_MATRIZ_SALAS - 1 && esta_na_porta_horizontal) {
            indice_sala_x++;
            jogador.posicao_centro.x = ESPESSURA_PAREDE + jogador.tamanho_aresta;
            matriz_salas_descobertas[indice_sala_y][indice_sala_x] = true;
        } else {
            jogador.posicao_centro.x = largura_tela - ESPESSURA_PAREDE - (jogador.tamanho_aresta * 0.5f);
        }
    }

    // --- RESOLUÇÃO DE COLISÃO NORTE (CIMA) ---
    if (caixa_jogador.y < ESPESSURA_PAREDE) {
        if (indice_sala_y > 0 && esta_na_porta_vertical) {
            indice_sala_y--;
            jogador.posicao_centro.y = altura_tela - ESPESSURA_PAREDE - jogador.tamanho_aresta;
            matriz_salas_descobertas[indice_sala_y][indice_sala_x] = true;
        } else {
            jogador.posicao_centro.y = ESPESSURA_PAREDE + (jogador.tamanho_aresta * 0.5f);
        }
    }
    // --- RESOLUÇÃO DE COLISÃO SUL (BAIXO) ---
    else if (caixa_jogador.y + caixa_jogador.height > altura_tela - ESPESSURA_PAREDE) {
        if (indice_sala_y < TAMANHO_MATRIZ_SALAS - 1 && esta_na_porta_vertical) {
            indice_sala_y++;
            jogador.posicao_centro.y = ESPESSURA_PAREDE + jogador.tamanho_aresta;
            matriz_salas_descobertas[indice_sala_y][indice_sala_x] = true;
        } else {
            jogador.posicao_centro.y = altura_tela - ESPESSURA_PAREDE - (jogador.tamanho_aresta * 0.5f);
        }
    }
}

void Masmorra::desenhar_interface_minimapa() const {
    const int largura_total_minimapa = TAMANHO_MATRIZ_SALAS * TAMANHO_MINIMAPA;
    const int posicao_inicial_x = GetScreenWidth() - largura_total_minimapa - POSICAO_LATERAL_MINIMAPA;

    DrawRectangle(
        posicao_inicial_x - BORDA_FUNDO_MINIMAPA,
        POSICAO_SUPERIOR_MINIMAPA - BORDA_FUNDO_MINIMAPA,
        largura_total_minimapa + (BORDA_FUNDO_MINIMAPA * 2),
        largura_total_minimapa + (BORDA_FUNDO_MINIMAPA * 2),
        COR_FUNDO_MINIMAPA
    );

    const int tamanho_interno = TAMANHO_MINIMAPA - ESPESSURA_GRADE_MINIMAPA;

    for (int eixo_y = 0; eixo_y < TAMANHO_MATRIZ_SALAS; eixo_y++) {
        for (int eixo_x = 0; eixo_x < TAMANHO_MATRIZ_SALAS; eixo_x++) {
            int posicao_bloco_x = posicao_inicial_x + (eixo_x * TAMANHO_MINIMAPA);
            int posicao_bloco_y = POSICAO_SUPERIOR_MINIMAPA + (eixo_y * TAMANHO_MINIMAPA);

            if (eixo_x == indice_sala_x && eixo_y == indice_sala_y) {
                DrawRectangle(posicao_bloco_x, posicao_bloco_y, tamanho_interno, tamanho_interno, WHITE);
            } else if (matriz_salas_descobertas[eixo_y][eixo_x]) {
                DrawRectangle(posicao_bloco_x, posicao_bloco_y, tamanho_interno, tamanho_interno, GRAY);
            } else {
                DrawRectangle(posicao_bloco_x, posicao_bloco_y, tamanho_interno, tamanho_interno, BLACK);
            }
        }
    }
}

void Masmorra::desenhar_cenario_sala() const {
    // Variáveis inteiras garantem zero conversões implícitas pela GPU no DrawRectangle
    const int tela_w = GetScreenWidth();
    const int tela_h = GetScreenHeight();
    const int espessura = static_cast<int>(ESPESSURA_PAREDE);
    const int porta = static_cast<int>(LARGURA_PORTA);
    const int meio_x = tela_w / 2;
    const int meio_y = tela_h / 2;
    const int metade_porta = porta / 2;

    DrawRectangle(0, 0, tela_w, tela_h, COR_DO_CHAO);

    // Geometria contínua das paredes
    DrawRectangle(0, 0, tela_w, espessura, COR_DA_PAREDE);
    DrawRectangle(0, tela_h - espessura, tela_w, espessura, COR_DA_PAREDE);
    DrawRectangle(0, 0, espessura, tela_h, COR_DA_PAREDE);
    DrawRectangle(tela_w - espessura, 0, espessura, tela_h, COR_DA_PAREDE);

    // Portas renderizadas condicionalmente
    if (indice_sala_y > 0) {
        DrawRectangle(meio_x - metade_porta, 0, porta, espessura, COR_DA_PORTA);
    }
    if (indice_sala_y < TAMANHO_MATRIZ_SALAS - 1) {
        DrawRectangle(meio_x - metade_porta, tela_h - espessura, porta, espessura, COR_DA_PORTA);
    }
    if (indice_sala_x > 0) {
        DrawRectangle(0, meio_y - metade_porta, espessura, porta, COR_DA_PORTA);
    }
    if (indice_sala_x < TAMANHO_MATRIZ_SALAS - 1) {
        DrawRectangle(tela_w - espessura, meio_y - metade_porta, espessura, porta, COR_DA_PORTA);
    }
}