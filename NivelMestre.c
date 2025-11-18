#include <stdio.h>
#include <stdlib.h> // Necessário para abs()
//NIVEL MESTRE
#define TAMANHO 10
#define TAMANHO_NAVIO 3
#define AGUA 0
#define NAVIO 3
#define HABILIDADE 5
#define TAMANHO_HABILIDADE 5

// Função auxiliar para verificar e posicionar navio
int posicionar_navio(int tabuleiro[TAMANHO][TAMANHO], int linha, int coluna, int direcao_linha, int direcao_coluna) {
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        int l = linha + i * direcao_linha;
        int c = coluna + i * direcao_coluna;

        if (l < 0 || l >= TAMANHO || c < 0 || c >= TAMANHO || tabuleiro[l][c] == NAVIO) {
            return 0; // Falha: fora dos limites ou sobreposição
        }
    }

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        int l = linha + i * direcao_linha;
        int c = coluna + i * direcao_coluna;
        tabuleiro[l][c] = NAVIO;
    }

    return 1; // Sucesso
}

// Função para aplicar matriz de habilidade no tabuleiro
void aplicar_habilidade(int tabuleiro[TAMANHO][TAMANHO], int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE], int origem_linha, int origem_coluna) {
    int offset = TAMANHO_HABILIDADE / 2;

    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            int l = origem_linha - offset + i;
            int c = origem_coluna - offset + j;

            if (l >= 0 && l < TAMANHO && c >= 0 && c < TAMANHO && habilidade[i][j] == 1 && tabuleiro[l][c] != NAVIO) {
                tabuleiro[l][c] = HABILIDADE;
            }
        }
    }
}

// Função para gerar matriz em forma de cone (↧)
void gerar_cone(int matriz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    int centro = TAMANHO_HABILIDADE / 2;
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            matriz[i][j] = (j >= centro - i && j <= centro + i) ? 1 : 0;
        }
    }
}

// Função para gerar matriz em forma de cruz (+)
void gerar_cruz(int matriz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    int centro = TAMANHO_HABILIDADE / 2;
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            matriz[i][j] = (i == centro || j == centro) ? 1 : 0;
        }
    }
}

// Função para gerar matriz em forma de octaedro (losango)
void gerar_octaedro(int matriz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    int centro = TAMANHO_HABILIDADE / 2;
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            matriz[i][j] = (abs(i - centro) + abs(j - centro) <= centro) ? 1 : 0;
        }
    }
}

int main() {
    int tabuleiro[TAMANHO][TAMANHO] = {0};

    // Posiciona navios e verifica sucesso
    if (!posicionar_navio(tabuleiro, 2, 4, 0, 1)) printf("Erro ao posicionar navio horizontal.\n");
    if (!posicionar_navio(tabuleiro, 5, 7, 1, 0)) printf("Erro ao posicionar navio vertical.\n");
    if (!posicionar_navio(tabuleiro, 0, 0, 1, 1)) printf("Erro ao posicionar navio diagonal ↘.\n");
    if (!posicionar_navio(tabuleiro, 0, TAMANHO - 1, 1, -1)) printf("Erro ao posicionar navio diagonal ↙.\n");

    // Matrizes de habilidade
    int cone[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int cruz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int octaedro[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];

    gerar_cone(cone);
    gerar_cruz(cruz);
    gerar_octaedro(octaedro);

    // Aplicar habilidades no tabuleiro
    aplicar_habilidade(tabuleiro, cone, 6, 2);      // Cone com origem em (6,2)
    aplicar_habilidade(tabuleiro, cruz, 4, 4);      // Cruz com origem em (4,4)
    aplicar_habilidade(tabuleiro, octaedro, 7, 7);  // Octaedro com origem em (7,7)

    // Exibir tabuleiro
    printf("\nTabuleiro Batalha Naval com Habilidades:\n\n");
    printf("Legenda: 0 = Água | 3 = Navio | 5 = Habilidade\n\n");

    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}
