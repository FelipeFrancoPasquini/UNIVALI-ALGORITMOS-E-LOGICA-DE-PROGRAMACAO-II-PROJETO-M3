#pragma once
#include "raylib.h"
#include "Jogador.h"
#include "Constantes.h"

struct Masmorra {
    int indiceSalaX = 0;
    int indiceSalaY = 0;
    bool matrizDeSalasDescobertas[QUANTIDADE_MAXIMA_SALAS][QUANTIDADE_MAXIMA_SALAS] = { false };

    void inicializarEstado();
    void verificar_colisoes_e_transicoes(Jogador& jogador);
    void desenhar_interface_minimapa() const;
    void desenhar_cenario_sala() const;
};