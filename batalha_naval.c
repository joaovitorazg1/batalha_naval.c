 include <stdio.h>

 define TAM_TABULEIRO 10
 define TAM_NAVIO 3
 define AGUA 0
 define NAVIO 3

int main() {
    int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO];
    int i, j;

    // --- 1. Inicializa o tabuleiro com 0 (água)
    for (i = 0; i < TAM_TABULEIRO; i++) {
        for (j = 0; j < TAM_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }

    // --- 2. Define as posições iniciais dos navios
    // Coordenadas iniciais (linha, coluna)
    int linhaNavioH = 2; // navio horizontal começando na linha 2
    int colunaNavioH = 4;

    int linhaNavioV = 5; // navio vertical começando na linha 5
    int colunaNavioV = 7;

    // --- 3. Posiciona o navio horizontal
    // Verifica se cabe dentro do tabuleiro
    if (colunaNavioH + TAM_NAVIO <= TAM_TABULEIRO) {
        for (j = 0; j < TAM_NAVIO; j++) {
            tabuleiro[linhaNavioH][colunaNavioH + j] = NAVIO;
        }
    } else {
        printf("Erro: navio horizontal fora do limite do tabuleiro.\n");
        return 1;
    }

    // --- 4. Posiciona o navio vertical
    // Verifica se cabe dentro do tabuleiro
    if (linhaNavioV + TAM_NAVIO <= TAM_TABULEIRO) {
        for (i = 0; i < TAM_NAVIO; i++) {
            // Garante que não há sobreposição
            if (tabuleiro[linhaNavioV + i][colunaNavioV] == AGUA) {
                tabuleiro[linhaNavioV + i][colunaNavioV] = NAVIO;
            } else {
                printf("Erro: sobreposição detectada ao posicionar o navio vertical.\n");
                return 1;
            }
        }
    } else {
        printf("Erro: navio vertical fora do limite do tabuleiro.\n");
        return 1;
    }

    // --- 5. Exibe o tabuleiro na tela
    printf("\n=== TABULEIRO DE BATALHA NAVAL ===\n\n");
    for (i = 0; i < TAM_TABULEIRO; i++) {
        for (j = 0; j < TAM_TABULEIRO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    printf("\nLegenda: 0 = Água | 3 = Navio\n");

    return 0;
