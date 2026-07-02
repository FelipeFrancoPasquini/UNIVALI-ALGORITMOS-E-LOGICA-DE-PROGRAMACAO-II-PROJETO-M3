#include "Jogador.h"

Rectangle Jogador::obterCaixaDeColisao() const {
    return { 
        posicaoCentro.x - tamanhoAresta / 2.0f, 
        posicaoCentro.y - tamanhoAresta / 2.0f, 
        tamanhoAresta, 
        tamanhoAresta 
    };
}

Vector2 Jogador::lerEntradaDeTeclado() const {
    Vector2 direcao = { 0.0f, 0.0f };
    
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) direcao.x += 1.0f;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) direcao.x -= 1.0f;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) direcao.y += 1.0f;
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) direcao.y -= 1.0f;
    
    return direcao;
}

void Jogador::processarMovimento(float tempoDecorrido) {
    Vector2 direcaoDesejada = lerEntradaDeTeclado();

    // Evita cálculo de normalização se o jogador estiver parado
    if (Vector2Length(direcaoDesejada) > 0.0f) {
        direcaoDesejada = Vector2Normalize(direcaoDesejada);
        Vector2 velocidadeFinal = Vector2Scale(direcaoDesejada, velocidadeDeMovimento * tempoDecorrido);
        posicaoCentro = Vector2Add(posicaoCentro, velocidadeFinal);
    }
}

void Jogador::desenhar_jogador() const {
    // Sombra (Desenhada ligeiramente abaixo do centro real)
    DrawEllipse(posicaoCentro.x, posicaoCentro.y + tamanhoAresta / 2.0f, tamanhoAresta / 1.5f, 10.0f, COR_DA_SOMBRA);
    
    // Corpo principal
    DrawRectangleRec(obterCaixaDeColisao(), BLUE);
}