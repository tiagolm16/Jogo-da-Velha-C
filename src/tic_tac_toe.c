#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

static void print_board(const char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            char c = board[i][j];
            if (c == ' ') {
                int pos = i * SIZE + j + 1;
                printf(" %d ", pos);
            } else {
                printf(" %c ", c);
            }
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---+---+---\n");
    }
    printf("\n");
}

static bool is_winner(const char board[SIZE][SIZE], char p) {
    for (int i = 0; i < SIZE; ++i) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return true;
    return false;
}

static bool is_draw(const char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            if (board[i][j] == ' ') return false;
    return true;
}

static void reset_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            board[i][j] = ' ';
}

static int read_move(const char board[SIZE][SIZE]) {
    int pos;
    while (1) {
        printf("Escolha uma casa (1-9): ");
        if (scanf("%d", &pos) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Entrada inválida. Tente novamente.\n");
            continue;
        }
        if (pos < 1 || pos > 9) {
            printf("Posição fora do intervalo. Tente novamente.\n");
            continue;
        }
        int r = (pos - 1) / SIZE;
        int c = (pos - 1) % SIZE;
        if (board[r][c] != ' ') {
            printf("Casa ocupada. Escolha outra.\n");
            continue;
        }
        return pos;
    }
}

int main(void) {
    char board[SIZE][SIZE];
    char player = 'X';
    int again = 0;

    do {
        reset_board(board);
        player = 'X';

        printf("=== Jogo da Velha (Tic-Tac-Toe) ===\n");
        printf("Jogadores: X e O\n");
        print_board(board);

        while (1) {
            printf("Vez do jogador %c\n", player);
            int pos = read_move(board);
            int r = (pos - 1) / SIZE;
            int c = (pos - 1) % SIZE;
            board[r][c] = player;
            print_board(board);

            if (is_winner(board, player)) {
                printf("Jogador %c venceu! \\o/\\n", player);
                break;
            }
            if (is_draw(board)) {
                printf("Empate!\\n");
                break;
            }
            player = (player == 'X') ? 'O' : 'X';
        }

        printf("Jogar novamente? 1=sim, 0=não: ");
        if (scanf("%d", &again) != 1) {
            again = 0;
        }
        int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
    } while (again == 1);

    printf("Obrigado por jogar!\\n");
    return 0;
}
