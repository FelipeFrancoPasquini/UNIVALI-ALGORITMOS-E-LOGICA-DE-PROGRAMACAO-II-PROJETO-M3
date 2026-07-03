#pragma once
#include "raylib.h"
#include "Jogador.h"
#include "Constantes.h"

struct Masmorra {
    int indice_sala_x = 0;
    int indice_sala_y = 0;
    bool matriz_salas_descobertas[TAMANHO_MATRIZ_SALAS][TAMANHO_MATRIZ_SALAS] = { false };

    void inicializar_estado();
    void verificar_colisoes_e_transicoes(Jogador& jogador);
    void desenhar_interface_minimapa() const;
    void desenhar_cenario_sala() const;
};