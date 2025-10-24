/*
 * Jogo da Velha feito para praticar lógica básica em C.
 * Usei funções pequenas e repetição para deixar o código fácil de acompanhar.
 */

#include <stdio.h>

#define TAM 9

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void iniciar_tabuleiro(char tabuleiro[]) {
    for (int i = 0; i < TAM; i++) {
        tabuleiro[i] = ' ';
    }
}

void mostrar_tabuleiro(const char tabuleiro[]) {
    printf("\n");
    for (int i = 0; i < TAM; i++) {
        char simbolo = tabuleiro[i];
        if (simbolo == ' ') {
            printf(" %d ", i + 1);
        } else {
            printf(" %c ", simbolo);
        }

        if ((i + 1) % 3 != 0) {
            printf("|");
        } else if (i != TAM - 1) {
            printf("\n---+---+---\n");
        }
    }
    printf("\n\n");
}

int verificar_vitoria(const char tabuleiro[], char simbolo) {
    int linhas[8][3] = {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        int a = linhas[i][0];
        int b = linhas[i][1];
        int c = linhas[i][2];
        if (tabuleiro[a] == simbolo && tabuleiro[b] == simbolo && tabuleiro[c] == simbolo) {
            return 1;
        }
    }
    return 0;
}

int verificar_empate(const char tabuleiro[]) {
    for (int i = 0; i < TAM; i++) {
        if (tabuleiro[i] == ' ') {
            return 0;
        }
    }
    return 1;
}

int ler_posicao(const char tabuleiro[]) {
    int posicao;
    while (1) {
        printf("Escolha uma casa (1 a 9): ");
        if (scanf("%d", &posicao) != 1) {
            printf("Entrada inválida. Tente de novo.\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer();

        if (posicao < 1 || posicao > 9) {
            printf("Use um número entre 1 e 9.\n");
            continue;
        }

        if (tabuleiro[posicao - 1] != ' ') {
            printf("Essa casa já foi usada.\n");
            continue;
        }

        return posicao - 1;
    }
}

int perguntar_novamente(void) {
    int resposta;
    while (1) {
        printf("Quer jogar outra vez? (1 = sim, 0 = não): ");
        if (scanf("%d", &resposta) != 1) {
            printf("Digite 1 ou 0.\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer();

        if (resposta == 0 || resposta == 1) {
            return resposta;
        }
        printf("Resposta inválida.\n");
    }
}

int main(void) {
    char tabuleiro[TAM];
    char jogadores[2][20];
    char simbolos[2] = {'X', 'O'};
    int placar[2] = {0, 0};
    int empates = 0;

    printf("=== Jogo da Velha ===\n");
    printf("Nome do jogador X (sem espaços): ");
    if (scanf("%19s", jogadores[0]) != 1) {
        return 1;
    }
    printf("Nome do jogador O (sem espaços): ");
    if (scanf("%19s", jogadores[1]) != 1) {
        return 1;
    }
    limpar_buffer();

    do {
        int jogador_da_vez = 0;
        iniciar_tabuleiro(tabuleiro);
        mostrar_tabuleiro(tabuleiro);

        while (1) {
            printf("Vez de %s (%c)\n", jogadores[jogador_da_vez], simbolos[jogador_da_vez]);
            int posicao = ler_posicao(tabuleiro);
            tabuleiro[posicao] = simbolos[jogador_da_vez];
            mostrar_tabuleiro(tabuleiro);

            if (verificar_vitoria(tabuleiro, simbolos[jogador_da_vez])) {
                printf("%s venceu!\n", jogadores[jogador_da_vez]);
                placar[jogador_da_vez]++;
                break;
            }

            if (verificar_empate(tabuleiro)) {
                printf("Empate!\n");
                empates++;
                break;
            }

            jogador_da_vez = 1 - jogador_da_vez;
        }

        printf("\nPlacar: %s %d x %d %s | Empates: %d\n\n",
               jogadores[0], placar[0], placar[1], jogadores[1], empates);
    } while (perguntar_novamente());

    printf("Obrigado por jogar!\n");
    return 0;
}
