/*
  Batalha Naval - Nível Iniciante
  - Tabuleiro fixo 10x10 (matriz)
  - Dois navios de tamanho 3: um horizontal e um vertical
  - Água = 0, Navio = 3
  Coordenadas dos navios são definidas diretamente no código (0-based)
*/

#include <stdio.h>
#include <stdbool.h>

#define LINHAS 10
#define COLUNAS 10
#define TAM_NAVIO 3
#define AGUA 0
#define NAVIO 3

/* Inicializa todas as posições do tabuleiro com AGUA (0) */
void inicializa_tabuleiro(int tab[LINHAS][COLUNAS]) {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tab[i][j] = AGUA;
        }
    }
}

/* Verifica se é possível posicionar um navio horizontalmente
   - linha: índice da linha (0-based)
   - coluna_inicio: índice da coluna inicial (0-based)
   Retorna true se o navio cabe dentro dos limites e não sobrepõe outro navio */
bool pode_posicionar_horizontal(int tab[LINHAS][COLUNAS], int linha, int coluna_inicio) {
    if (linha < 0 || linha >= LINHAS) return false;
    if (coluna_inicio < 0 || coluna_inicio + TAM_NAVIO > COLUNAS) return false;
    for (int c = coluna_inicio; c < coluna_inicio + TAM_NAVIO; c++) {
        if (tab[linha][c] != AGUA) return false;
    }
    return true;
}

/* Verifica se é possível posicionar um navio verticalmente
   - linha_inicio: índice da linha inicial (0-based)
   - coluna: índice da coluna (0-based)
*/
bool pode_posicionar_vertical(int tab[LINHAS][COLUNAS], int linha_inicio, int coluna) {
    if (coluna < 0 || coluna >= COLUNAS) return false;
    if (linha_inicio < 0 || linha_inicio + TAM_NAVIO > LINHAS) return false;
    for (int r = linha_inicio; r < linha_inicio + TAM_NAVIO; r++) {
        if (tab[r][coluna] != AGUA) return false;
    }
    return true;
}

/* Posiciona navio horizontal (assume que foi validado) */
void posiciona_horizontal(int tab[LINHAS][COLUNAS], int linha, int coluna_inicio) {
    for (int c = coluna_inicio; c < coluna_inicio + TAM_NAVIO; c++) {
        tab[linha][c] = NAVIO;
    }
}

/* Posiciona navio vertical (assume que foi validado) */
void posiciona_vertical(int tab[LINHAS][COLUNAS], int linha_inicio, int coluna) {
    for (int r = linha_inicio; r < linha_inicio + TAM_NAVIO; r++) {
        tab[r][coluna] = NAVIO;
    }
}

/* Imprime o tabuleiro de forma organizada */
void imprime_tabuleiro(int tab[LINHAS][COLUNAS]) {
    printf("   ");
    for (int c = 0; c < COLUNAS; c++) printf(" %d ", c);
    printf("\n");
    for (int i = 0; i < LINHAS; i++) {
        printf("%2d ", i);
        for (int j = 0; j < COLUNAS; j++) {
            printf(" %d ", tab[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    int tab[LINHAS][COLUNAS];
    inicializa_tabuleiro(tab);

    /* Coordenadas definidas diretamente no código (0-based)
       Garanta que estes valores mantenham os navios dentro do tabuleiro
       e que não haja sobreposição. */

    /* Navio horizontal (linha, coluna_inicio) */
    int linha_h = 1;
    int col_h = 2;

    /* Navio vertical (linha_inicio, coluna) */
    int linha_v = 4;
    int col_v = 2;

    /* Tenta posicionar o navio horizontal */
    if (pode_posicionar_horizontal(tab, linha_h, col_h)) {
        posiciona_horizontal(tab, linha_h, col_h);
        printf("Navio horizontal posicionado em (%d,%d).\n", linha_h, col_h);
    } else {
        printf("Não foi possível posicionar navio horizontal em (%d,%d).\n", linha_h, col_h);
    }

    /* Tenta posicionar o navio vertical */
    if (pode_posicionar_vertical(tab, linha_v, col_v)) {
        posiciona_vertical(tab, linha_v, col_v);
        printf("Navio vertical posicionado em (%d,%d).\n", linha_v, col_v);
    } else {
        printf("Não foi possível posicionar navio vertical em (%d,%d).\n", linha_v, col_v);
    }

    printf("\nTabuleiro:\n");
    imprime_tabuleiro(tab);

    return 0;
}
