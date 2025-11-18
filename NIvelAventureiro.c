#include <stdio.h>
//NIVEL AVENTUREIRO
#define TAMANHO 10
#define TAMANHO_NAVIO 3
#define AGUA 0
#define NAVIO 3

// Função auxiliar para verificar e posicionar navio
int posicionar_navio(int tabuleiro[TAMANHO][TAMANHO], int linha, int coluna, int direcao_linha, int direcao_coluna) {
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        int l = linha + i * direcao_linha;
        int c = coluna + i * direcao_coluna;

        // Verifica limites
        if (l < 0 || l >= TAMANHO || c < 0 || c >= TAMANHO) {
            printf("Erro: navio fora dos limites (%d,%d).\n", l, c);
            return 0;
        }

        // Verifica sobreposição
        if (tabuleiro[l][c] == NAVIO) {
            printf("Erro: sobreposição detectada em (%d,%d).\n", l, c);
            return 0;
        }
    }

    // Posiciona navio
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        int l = linha + i * direcao_linha;
        int c = coluna + i * direcao_coluna;
        tabuleiro[l][c] = NAVIO;
    }

    return 1;
}

int main() {
    int tabuleiro[TAMANHO][TAMANHO] = {0}; // Inicializa todas as posições com água (0)

    // Coordenadas iniciais dos navios
    int linha_horizontal = 2, coluna_horizontal = 4;
    int linha_vertical = 5, coluna_vertical = 7;
    int linha_diag1 = 0, coluna_diag1 = 0;             // Diagonal principal (↘)
    int linha_diag2 = 0, coluna_diag2 = TAMANHO - 1;   // Diagonal secundária (↙)

    int sobreposicao = 0;

    // Posiciona os quatro navios
    sobreposicao += !posicionar_navio(tabuleiro, linha_horizontal, coluna_horizontal, 0, 1); // Horizontal →
    sobreposicao += !posicionar_navio(tabuleiro, linha_vertical, coluna_vertical, 1, 0);     // Vertical ↓
    sobreposicao += !posicionar_navio(tabuleiro, linha_diag1, coluna_diag1, 1, 1);           // Diagonal ↘
    sobreposicao += !posicionar_navio(tabuleiro, linha_diag2, coluna_diag2, 1, -1);          // Diagonal ↙

    if (sobreposicao > 0) {
        printf("\nNão foi possível posicionar todos os navios corretamente.\n");
        return 1;
    }

    // Exibe o tabuleiro
    printf("\nTabuleiro Batalha Naval:\n\n");
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}
