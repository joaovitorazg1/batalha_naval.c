include <stdio.h>

define TAM 10        // tamanho do tabuleiro (10x10)
define TAM_NAVIO 3   // tamanho fixo de cada navio
define AGUA 0
define NAVIO 3
define EFEITO 5

// --- tamanhos das matrizes de habilidade (escolhidos razoáveis) ---
define SIZE_CONE 7     // cone 7x7 (origem no topo central dentro da submatriz)
define SIZE_CROSS 7    // cruz 7x7 (origem no centro)
define SIZE_OCT 7      // octaedro/losango 7x7 (origem no centro)

int main(void) {
    int tabuleiro[TAM][TAM];
    int efeito[TAM][TAM]; // overlay de efeitos (0 = sem efeito, 1 = efeito)
    int i, j;

    // -------- 1) inicializa tabuleiro e overlay de efeitos com água/sem efeito ----------
    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            tabuleiro[i][j] = AGUA;
            efeito[i][j] = 0;
        }
    }

    // -------- 2) posiciona 4 navios (tamanho 3) - 2 normais e 2 diagonais ----------
    // Navio horizontal (linha, coluna de início)
    int h_row = 2, h_col = 1;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[h_row][h_col + i] = NAVIO;
    }

    // Navio vertical (linha, coluna de início)
    int v_row = 5, v_col = 7;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[v_row + i][v_col] = NAVIO;
    }

    // Navio diagonal principal (↘) - começa em (0,0)
    int d1_row = 0, d1_col = 0;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[d1_row + i][d1_col + i] = NAVIO;
    }

    // Navio diagonal secundária (↙) - começa em (0,9)
    int d2_row = 0, d2_col = 9;
    for (i = 0; i < TAM_NAVIO; i++) {
        tabuleiro[d2_row + i][d2_col - i] = NAVIO;
    }

    // -------- 3) construir dinamicamente as matrizes de habilidade (0/1) ----------
    // A construção usa condicionais em loops aninhados conforme pedido.

    // Cone (origem no topo da submatriz, expandindo para baixo)
    int cone[SIZE_CONE][SIZE_CONE];
    int mid_cone_col = SIZE_CONE / 2;
    for (i = 0; i < SIZE_CONE; i++) {
        for (j = 0; j < SIZE_CONE; j++) {
            // regra do cone: no nível de linha i (0 no topo), colunas marcadas
            // são aquelas cuja distância ao centro <= i (comodifica largura crescente)
            if ( (j - mid_cone_col) < 0 ? (mid_cone_col - j) <= i : (j - mid_cone_col) <= i ) {
                cone[i][j] = 1;
            } else {
                cone[i][j] = 0;
            }
        }
    }

    // Cruz (origem no centro da submatriz)
    int cross[SIZE_CROSS][SIZE_CROSS];
    int mid_cross = SIZE_CROSS / 2;
    for (i = 0; i < SIZE_CROSS; i++) {
        for (j = 0; j < SIZE_CROSS; j++) {
            // regra da cruz: marca a linha do centro e a coluna do centro
            if (i == mid_cross || j == mid_cross) {
                cross[i][j] = 1;
            } else {
                cross[i][j] = 0;
            }
        }
    }

    // Octaedro visto frontal (losango/diamante) - condição de Manhattan distance
    int oct[SIZE_OCT][SIZE_OCT];
    int mid_oct = SIZE_OCT / 2;
    for (i = 0; i < SIZE_OCT; i++) {
        for (j = 0; j < SIZE_OCT; j++) {
            int dist = (i > mid_oct ? i - mid_oct : mid_oct - i) + (j > mid_oct ? j - mid_oct : mid_oct - j);
            // distância Manhattan <= mid gera um losango centrado
            if (dist <= mid_oct) {
                oct[i][j] = 1;
            } else {
                oct[i][j] = 0;
            }
        }
    }

    // -------- 4) definir pontos de origem no tabuleiro para cada habilidade ----------
    // Esses pontos são diretamente definidos no código (simplificação do exercício).
    // Cada ponto de origem será o centro onde a matriz de habilidade será sobreposta.
    int origemConeRow = 1, origemConeCol = 3;   // ponto de origem para cone
    int origemCrossRow = 4, origemCrossCol = 4; // origem para cruz
    int origemOctRow = 7, origemOctCol = 2;     // origem para octaedro

    // -------- 5) sobrepor cada matriz de habilidade ao overlay 'efeito' ----------
    // Para centralizar: a célula (r,c) da matriz de habilidade corresponde a
    // boardRow = origemRow + (r - mid) and boardCol = origemCol + (c - mid)
    // Checar limites antes de marcar efeito.

    // Função inline-like: aplicar matriz 'mat' de tamanho 'size' com mid 'mid' sobre origem (oRow,oCol)
    // Implementado manualmente 3x (para cone, cross, oct) usando loops aninhados e condicionais.

    // Aplicar Cone
    for (i = 0; i < SIZE_CONE; i++) {
        for (j = 0; j < SIZE_CONE; j++) {
            if (cone[i][j] == 1) {
                int boardR = origemConeRow + (i - 0); 
                // NOTA: cone foi construído com origem "top" na linha 0 da submatriz,
                // então ajustamos verticalmente usando (i - 0). Para centralizar horizontalmente,
                // subtraímos mid_cone_col de j:
                int boardC = origemConeCol + (j - mid_cone_col);
                // Verifica limites do tabuleiro
                if (boardR >= 0 && boardR < TAM && boardC >= 0 && boardC < TAM) {
                    efeito[boardR][boardC] = 1;
                }
            }
        }
    }

    // Aplicar Cruz (centro da matriz deve ficar na origem)
    for (i = 0; i < SIZE_CROSS; i++) {
        for (j = 0; j < SIZE_CROSS; j++) {
            if (cross[i][j] == 1) {
                int boardR = origemCrossRow + (i - mid_cross);
                int boardC = origemCrossCol + (j - mid_cross);
                if (boardR >= 0 && boardR < TAM && boardC >= 0 && boardC < TAM) {
                    efeito[boardR][boardC] = 1;
                }
            }
        }
    }

    // Aplicar Octaedro/Losango (centro da matriz deve ficar na origem)
    for (i = 0; i < SIZE_OCT; i++) {
        for (j = 0; j < SIZE_OCT; j++) {
            if (oct[i][j] == 1) {
                int boardR = origemOctRow + (i - mid_oct);
                int boardC = origemOctCol + (j - mid_oct);
                if (boardR >= 0 && boardR < TAM && boardC >= 0 && boardC < TAM) {
                    efeito[boardR][boardC] = 1;
                }
            }
        }
    }

    // -------- 6) Exibir o tabuleiro final com prioridades de impressão ----------
    // Prioridade visual: se efeito (overlay) presente -> mostrar EFEITO (5)
    // caso contrário, se houver navio -> mostrar NAVIO (3)
    // caso contrário -> AGUA (0)
    printf("\n=== TABULEIRO COM NAVIOS E ÁREAS DE EFEITO ===\n\n");
    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            if (efeito[i][j]) {
                // posição dentro da área de efeito
                printf("%d ", EFEITO);
            } else if (tabuleiro[i][j] == NAVIO) {
                // navio sem efeito sobreposto
                printf("%d ", NAVIO);
            } else {
                // água
                printf("%d ", AGUA);
            }
        }
        printf("\n");
    }

    printf("\nLegenda: 0 = Água | 3 = Navio | 5 = Área de efeito\n");
    printf("\nObservação: áreas de efeito são mostradas com prioridade visual sobre navios.\n");

    return 0;
}
