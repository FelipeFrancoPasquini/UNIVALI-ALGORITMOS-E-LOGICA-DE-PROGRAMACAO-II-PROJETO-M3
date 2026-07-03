#include "Jogador.h"

Rectangle Jogador::obter_caixa_de_colisao() const {
    const float metade_aresta = tamanho_aresta * 0.5f;

    return {
        posicao_centro.x - metade_aresta,
        posicao_centro.y - metade_aresta,
        tamanho_aresta,
        tamanho_aresta
    };
}

Vector2 Jogador::ler_entrada_de_teclado() const {
    return {
        static_cast<float>((IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) - (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A))),
        static_cast<float>((IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) - (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)))
    };
}

void Jogador::processar_movimento(float tempo_decorrido) {
    Vector2 direcao = ler_entrada_de_teclado();

    if (direcao.x != 0.0f || direcao.y != 0.0f) {
        direcao = Vector2Normalize(direcao);

        // Operações aritméticas diretas eliminam o overhead do Raymath
        const float multiplicador_velocidade = velocidade_de_movimento * tempo_decorrido;
        posicao_centro.x += direcao.x * multiplicador_velocidade;
        posicao_centro.y += direcao.y * multiplicador_velocidade;
    }
}

void Jogador::desenhar_jogador() const {
    const float metade_aresta = tamanho_aresta * 0.5f;

    // Extração de Variáveis Mágicas para facilitar alterações de Design
    const float proporcao_sombra = tamanho_aresta * 0.66f; // Equivalente matemático a dividir por 1.5
    const float altura_sombra = 10.0f;
    const Color COR_DO_JOGADOR = BLUE;

    DrawEllipse(
        static_cast<int>(posicao_centro.x),
        static_cast<int>(posicao_centro.y + metade_aresta),
        proporcao_sombra,
        altura_sombra,
        COR_DA_SOMBRA
    );

    DrawRectangleRec(obter_caixa_de_colisao(), COR_DO_JOGADOR);
}