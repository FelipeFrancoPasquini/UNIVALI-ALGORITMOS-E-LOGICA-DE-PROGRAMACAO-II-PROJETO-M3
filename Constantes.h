#pragma once
#include "raylib.h"

//Configurações do mapa.
constexpr float ESPESSURA_PAREDE = 60.0f;
constexpr float LARGURA_PORTA = 200.0f;
constexpr int TAMANHO_MATRIZ_SALAS = 4;

//Configurações do minimapa.
constexpr int TAMANHO_MINIMAPA = 50;
constexpr int POSICAO_LATERAL_MINIMAPA = 20;
constexpr int POSICAO_SUPERIOR_MINIMAPA = 20;
constexpr int ESPESSURA_GRADE_MINIMAPA = 1;
constexpr int BORDA_FUNDO_MINIMAPA = 10;

//Paleta de cores.
constexpr Color COR_DO_CHAO = { 50, 40, 40, 255 };
constexpr Color COR_DA_PAREDE = DARKGRAY;
constexpr Color COR_DA_PORTA = BROWN;
constexpr Color COR_DA_SOMBRA = { 0, 0, 0, 120 };
constexpr Color COR_FUNDO_MINIMAPA = { 0, 0, 0, 150 };