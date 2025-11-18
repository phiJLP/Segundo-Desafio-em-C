#include <stdio.h>
//NIVE NOVATO
#define TAMANHO 10
#define TAMANHO_OR 3

int main() {
    int tabuleiro[TAMANHO][TAMANHO] = {0}; // Inicializa todas as posições com 0 (água)

    int navio_horizontal[TAMANHO_OR] = {3, 3, 3}; // Navio horizontal
    int navio_vertical[TAMANHO_OR] = {3, 3, 3};   // Navio vertical

    // Coordenadas iniciais dos navios
    int linha_horizontal = 2;
    int coluna_horizontal = 4;

    int linha_vertical = 5;
    int coluna_vertical = 7;

    // Posiciona o navio horizontal
    for (int i = 0; i < TAMANHO_OR; i++) {
        tabuleiro[linha_horizontal][coluna_horizontal + i] = navio_horizontal[i];
    }

    // Posiciona o navio vertical
    for (int i = 0; i < TAMANHO_OR; i++) {
        tabuleiro[linha_vertical + i][coluna_vertical] = navio_vertical[i];
    }

    // Exibe o tabuleiro
    printf("Tabuleiro Batalha Naval:\n\n");
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}
