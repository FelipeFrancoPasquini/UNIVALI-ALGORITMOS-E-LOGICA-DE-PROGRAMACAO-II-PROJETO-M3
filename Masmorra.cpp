#include "Masmorra.h"

void Masmorra::inicializarEstado() {
    indiceSalaX = 0; 
    indiceSalaY = 0;
    
    for(int eixoY = 0; eixoY < QUANTIDADE_MAXIMA_SALAS; eixoY++) {
        for(int eixoX = 0; eixoX < QUANTIDADE_MAXIMA_SALAS; eixoX++) {
            matrizDeSalasDescobertas[eixoY][eixoX] = false;
        }
    }
    matrizDeSalasDescobertas[0][0] = true;
}

void Masmorra::verificar_colisoes_e_transicoes(Jogador& jogador) {
    const float larguraDaTela = GetScreenWidth();
    const float alturaDaTela = GetScreenHeight();
    const float meioDaTelaX = larguraDaTela / 2.0f;
    const float meioDaTelaY = alturaDaTela / 2.0f;
    const float metadeDaPorta = LARGURA_DA_PORTA / 2.0f;
    
    Rectangle caixaJogador = jogador.obterCaixaDeColisao();

    // Valida se o jogador está totalmente contido na área de passagem da porta
    bool estaNaPortaVertical = (caixaJogador.x > meioDaTelaX - metadeDaPorta) && 
                               (caixaJogador.x + caixaJogador.width < meioDaTelaX + metadeDaPorta);
                               
    bool estaNaPortaHorizontal = (caixaJogador.y > meioDaTelaY - metadeDaPorta) && 
                                 (caixaJogador.y + caixaJogador.height < meioDaTelaY + metadeDaPorta);

    // --- RESOLUÇÃO DE COLISÃO OESTE (ESQUERDA) ---
    if (caixaJogador.x < ESPESSURA_DA_PAREDE) {
        if (indiceSalaX > 0 && estaNaPortaHorizontal) {
            indiceSalaX--;
            jogador.posicaoCentro.x = larguraDaTela - ESPESSURA_DA_PAREDE - jogador.tamanhoAresta;
            matrizDeSalasDescobertas[indiceSalaY][indiceSalaX] = true;
        } else {
            jogador.posicaoCentro.x = ESPESSURA_DA_PAREDE + jogador.tamanhoAresta / 2.0f;
        }
    }
    // --- RESOLUÇÃO DE COLISÃO LESTE (DIREITA) ---
    else if (caixaJogador.x + caixaJogador.width > larguraDaTela - ESPESSURA_DA_PAREDE) {
        if (indiceSalaX < QUANTIDADE_MAXIMA_SALAS - 1 && estaNaPortaHorizontal) {
            indiceSalaX++;
            jogador.posicaoCentro.x = ESPESSURA_DA_PAREDE + jogador.tamanhoAresta;
            matrizDeSalasDescobertas[indiceSalaY][indiceSalaX] = true;
        } else {
            jogador.posicaoCentro.x = larguraDaTela - ESPESSURA_DA_PAREDE - jogador.tamanhoAresta / 2.0f;
        }
    }
    
    // --- RESOLUÇÃO DE COLISÃO NORTE (CIMA) ---
    if (caixaJogador.y < ESPESSURA_DA_PAREDE) {
        if (indiceSalaY > 0 && estaNaPortaVertical) {
            indiceSalaY--;
            jogador.posicaoCentro.y = alturaDaTela - ESPESSURA_DA_PAREDE - jogador.tamanhoAresta;
            matrizDeSalasDescobertas[indiceSalaY][indiceSalaX] = true;
        } else {
            jogador.posicaoCentro.y = ESPESSURA_DA_PAREDE + jogador.tamanhoAresta / 2.0f;
        }
    }
    // --- RESOLUÇÃO DE COLISÃO SUL (BAIXO) ---
    else if (caixaJogador.y + caixaJogador.height > alturaDaTela - ESPESSURA_DA_PAREDE) {
        if (indiceSalaY < QUANTIDADE_MAXIMA_SALAS - 1 && estaNaPortaVertical) {
            indiceSalaY++;
            jogador.posicaoCentro.y = ESPESSURA_DA_PAREDE + jogador.tamanhoAresta;
            matrizDeSalasDescobertas[indiceSalaY][indiceSalaX] = true;
        } else {
            jogador.posicaoCentro.y = alturaDaTela - ESPESSURA_DA_PAREDE - jogador.tamanhoAresta / 2.0f;
        }
    }
}

void Masmorra::desenhar_interface_minimapa() const {
    const int larguraTotalMinimapa = QUANTIDADE_MAXIMA_SALAS * TAMANHO_BLOCO_MINIMAPA;
    const int posicaoInicialX = GetScreenWidth() - larguraTotalMinimapa - MARGEM_LATERAL_MINIMAPA;
    
    // Fundo do minimapa dinâmico
    DrawRectangle(
        posicaoInicialX - BORDA_FUNDO_MINIMAPA, 
        MARGEM_SUPERIOR_MINIMAPA - BORDA_FUNDO_MINIMAPA, 
        larguraTotalMinimapa + (BORDA_FUNDO_MINIMAPA * 2), 
        larguraTotalMinimapa + (BORDA_FUNDO_MINIMAPA * 2), 
        COR_FUNDO_MINIMAPA
    );

    // Grid de salas
    for (int eixoY = 0; eixoY < QUANTIDADE_MAXIMA_SALAS; eixoY++) {
        for (int eixoX = 0; eixoX < QUANTIDADE_MAXIMA_SALAS; eixoX++) {
            int posicaoBlocoX = posicaoInicialX + (eixoX * TAMANHO_BLOCO_MINIMAPA);
            int posicaoBlocoY = MARGEM_SUPERIOR_MINIMAPA + (eixoY * TAMANHO_BLOCO_MINIMAPA);
            int tamanhoInterno = TAMANHO_BLOCO_MINIMAPA - ESPACAMENTO_BLOCO_MINIMAPA;

            if (eixoX == indiceSalaX && eixoY == indiceSalaY) {
                DrawRectangle(posicaoBlocoX, posicaoBlocoY, tamanhoInterno, tamanhoInterno, WHITE);
            } else if (matrizDeSalasDescobertas[eixoY][eixoX]) {
                DrawRectangle(posicaoBlocoX, posicaoBlocoY, tamanhoInterno, tamanhoInterno, GRAY);
            } else {
                DrawRectangle(posicaoBlocoX, posicaoBlocoY, tamanhoInterno, tamanhoInterno, BLACK);
            }
        }
    }
}

void Masmorra::desenhar_cenario_sala() const {
    const float larguraDaTela = GetScreenWidth();
    const float alturaDaTela = GetScreenHeight();
    const float meioDaTelaX = larguraDaTela / 2.0f;
    const float meioDaTelaY = alturaDaTela / 2.0f;
    const float metadeDaPorta = LARGURA_DA_PORTA / 2.0f;

    DrawRectangle(0, 0, larguraDaTela, alturaDaTela, COR_DO_CHAO);

    // Geometria contínua das paredes
    DrawRectangle(0, 0, larguraDaTela, ESPESSURA_DA_PAREDE, COR_DA_PAREDE);
    DrawRectangle(0, alturaDaTela - ESPESSURA_DA_PAREDE, larguraDaTela, ESPESSURA_DA_PAREDE, COR_DA_PAREDE);
    DrawRectangle(0, 0, ESPESSURA_DA_PAREDE, alturaDaTela, COR_DA_PAREDE);
    DrawRectangle(larguraDaTela - ESPESSURA_DA_PAREDE, 0, ESPESSURA_DA_PAREDE, alturaDaTela, COR_DA_PAREDE);

    // Passagens das portas renderizadas apenas se existir sala conectada
    if (indiceSalaY > 0) {
        DrawRectangle(meioDaTelaX - metadeDaPorta, 0, LARGURA_DA_PORTA, ESPESSURA_DA_PAREDE, COR_DA_PORTA);
    }
    if (indiceSalaY < QUANTIDADE_MAXIMA_SALAS - 1) {
        DrawRectangle(meioDaTelaX - metadeDaPorta, alturaDaTela - ESPESSURA_DA_PAREDE, LARGURA_DA_PORTA, ESPESSURA_DA_PAREDE, COR_DA_PORTA);
    }
    if (indiceSalaX > 0) {
        DrawRectangle(0, meioDaTelaY - metadeDaPorta, ESPESSURA_DA_PAREDE, LARGURA_DA_PORTA, COR_DA_PORTA);
    }
    if (indiceSalaX < QUANTIDADE_MAXIMA_SALAS - 1) {
        DrawRectangle(larguraDaTela - ESPESSURA_DA_PAREDE, meioDaTelaY - metadeDaPorta, ESPESSURA_DA_PAREDE, LARGURA_DA_PORTA, COR_DA_PORTA);
    }
}