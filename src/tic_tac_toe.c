#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 3
#define NAME_SIZE 50

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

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

static int read_int(const char *prompt, int min, int max) {
    int value;
    while (true) {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1) {
            clear_input_buffer();
            printf("Entrada inválida. Tente novamente.\n");
            continue;
        }
        clear_input_buffer();
        if (value < min || value > max) {
            printf("Valor fora do intervalo. Tente novamente.\n");
            continue;
        }
        return value;
    }
}

static int read_move(const char board[SIZE][SIZE]) {
    int pos;
    while (true) {
        pos = read_int("Escolha uma casa (1-9): ", 1, 9);
        int r = (pos - 1) / SIZE;
        int c = (pos - 1) % SIZE;
        if (board[r][c] != ' ') {
            printf("Casa ocupada. Escolha outra.\n");
            continue;
        }
        return pos;
    }
}

static bool is_blank(const char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (!isspace((unsigned char)text[i])) {
            return false;
        }
    }
    return true;
}

static void read_player_name(const char *prompt, char *name, size_t size, char fallback) {
    printf("%s", prompt);
    if (!fgets(name, (int)size, stdin)) {
        snprintf(name, size, "Jogador %c", fallback);
        clear_input_buffer();
        return;
    }
    name[strcspn(name, "\n")] = '\0';
    if (name[0] == '\0' || is_blank(name)) {
        snprintf(name, size, "Jogador %c", fallback);
    }
}

static void print_instructions(void) {
    printf("Digite o número da casa para posicionar sua jogada.\n");
    printf("A numeração é a seguinte:\n");
    char example[SIZE][SIZE] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };
    print_board(example);
}

static void show_scoreboard(const char names[2][NAME_SIZE], const int wins[2], int draws) {
    printf("\n=== Placar Atual ===\n");
    printf("%s (X): %d vitória(s)\n", names[0], wins[0]);
    printf("%s (O): %d vitória(s)\n", names[1], wins[1]);
    printf("Empates: %d\n", draws);
    printf("====================\n\n");
}

int main(void) {
    char board[SIZE][SIZE];
    const char symbols[2] = {'X', 'O'};
    char names[2][NAME_SIZE];
    int wins[2] = {0, 0};
    int draws = 0;
    int again = 0;

    printf("=== Jogo da Velha (Tic-Tac-Toe) ===\n");
    read_player_name("Nome do jogador X: ", names[0], sizeof(names[0]), 'X');
    read_player_name("Nome do jogador O: ", names[1], sizeof(names[1]), 'O');
    print_instructions();

    do {
        reset_board(board);
        int current = 0;

        printf("Jogadores: %s (X) e %s (O)\n", names[0], names[1]);
        print_board(board);

        while (true) {
            printf("Vez de %s (%c)\n", names[current], symbols[current]);
            int pos = read_move(board);
            int r = (pos - 1) / SIZE;
            int c = (pos - 1) % SIZE;
            board[r][c] = symbols[current];
            print_board(board);

            if (is_winner(board, symbols[current])) {
                printf("%s (%c) venceu! \\o/\\n", names[current], symbols[current]);
                ++wins[current];
                break;
            }
            if (is_draw(board)) {
                printf("Empate!\\n");
                ++draws;
                break;
            }
            current = 1 - current;
        }

        show_scoreboard(names, wins, draws);

        again = read_int("Jogar novamente? 1=sim, 0=não: ", 0, 1);
    } while (again == 1);

    printf("Obrigado por jogar!\\n");
    return 0;
}
