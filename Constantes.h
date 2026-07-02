#pragma once
#include "raylib.h"

// --- DIMENSÕES E LIMITES ---
constexpr float ESPESSURA_DA_PAREDE = 40.0f;
constexpr float LARGURA_DA_PORTA = 150.0f;
constexpr int QUANTIDADE_MAXIMA_SALAS = 4;

// --- CONFIGURAÇÕES DO MINIMAPA ---
constexpr int TAMANHO_BLOCO_MINIMAPA = 25;
constexpr int MARGEM_LATERAL_MINIMAPA = 20;
constexpr int MARGEM_SUPERIOR_MINIMAPA = 20;
constexpr int ESPACAMENTO_BLOCO_MINIMAPA = 2; // Espaço interno entre os quadrados
constexpr int BORDA_FUNDO_MINIMAPA = 5;

// --- PALETA DE CORES ---
constexpr Color COR_DO_CHAO = { 50, 40, 40, 255 };
constexpr Color COR_DA_PAREDE = DARKGRAY;
constexpr Color COR_DA_PORTA = BROWN;
constexpr Color COR_DA_SOMBRA = { 0, 0, 0, 120 };
constexpr Color COR_FUNDO_MINIMAPA = { 0, 0, 0, 150 };