#pragma once
#include "raylib.h"
#include "raymath.h"
#include "Constantes.h"

struct Jogador {
    Vector2 posicao_centro;
    float tamanho_aresta = 40.0f;
    float velocidade_de_movimento = 400.0f;

    Rectangle obter_caixa_de_colisao() const;
    Vector2 ler_entrada_de_teclado() const;
    void processar_movimento(float tempoDecorrido);
    void desenhar_jogador() const;
};