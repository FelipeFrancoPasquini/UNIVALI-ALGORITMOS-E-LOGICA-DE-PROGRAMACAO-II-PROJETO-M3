#pragma once
#include "raylib.h"
#include "raymath.h"
#include "Constantes.h"

struct Jogador {
    Vector2 posicaoCentro;
    float tamanhoAresta = 40.0f;
    float velocidadeDeMovimento = 400.0f;

    Rectangle obterCaixaDeColisao() const;
    Vector2 lerEntradaDeTeclado() const;
    void processarMovimento(float tempoDecorrido);
    void desenhar_jogador() const;
};