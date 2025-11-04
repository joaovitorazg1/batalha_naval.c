#include <stdio.h>

 define TAM 10   // Tamanho fixo do tabuleiro 10x10
 define NAVIO 3  // Valor que representa as partes dos navios
 define AGUA 0   // Valor que representa água
 define TAM_NAVIO 3  // Tamanho fixo de cada navio

int main() {
    int tabuleiro[TAM][TAM];
    int i, j;

    // ==============================
    // 1. Inicializar o tabuleiro
    // ==============================
    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }

    // ==============================
    // 2. Posicionar quatro navios
    // ==============================

    // --- Navio 1 (horizontal) ---
    int linhaH = 2, colunaH = 1;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaH][colunaH + i] = NAVIO;
    }

    // --- Navio 2 (vertical) ---
    int linhaV = 5, colunaV = 7;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaV + i][colunaV] = NAVIO;
    }

    // --- Navio 3 (diagonal principal ↘) ---
    int linhaD1 = 0, colunaD1 = 0;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaD1 + i][colunaD1 + i] = NAVIO;
    }

    // --- Navio 4 (diagonal secundária ↙) ---
    int linhaD2 = 0, colunaD2 = 9;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[linhaD2 + i][colunaD2 - i] = NAVIO;
    }

    // ==============================
    // 3. Exibir o tabuleiro completo
    // ==============================
    printf("=== TABULEIRO DE BATALHA NAVAL ===\n\n");

    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    printf("\nLegenda: 0 = Água, 3 = Navio\n");

    return 0;
}
