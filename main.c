#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>

#define cols 25
#define rows 15

// Structs
typedef struct {
    int col, row;
} SnakePart;

typedef struct {
    SnakePart parts[cols * rows];
    int length;
} Snake;

typedef struct {
    bool consumed;
    int col, row;
} Food;

// Global variables
Snake snake;
Food food;
bool isGameOver = false;
bool exitProgram = false;
char board[cols * rows];
int dx = 0, dy = 0;
int score = 0;

// Functions
int clamp(const int val, const int min, const int max) {
    if (val < min) {
        return min;
    }
    if (val > max) {
        return max;
    }
    return val;
}

void clear_screen() {
    system("cls");
}

void fill_board() {
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            if (x == 0 || y == 0 || x == cols - 1 || y == rows - 1) {
                board[y * cols + x] = '#';
            } else if (food.row == y && food.col == x) {
                board[y * cols + x] = '+';
            } else {
                board[y * cols + x] = ' ';
            }
        }
    }
}

void print_board() {
    clear_screen();

    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            putch(board[y * cols + x]);
        }
        putch('\n');
    }
    printf("Score: %d", score);

    if (isGameOver) {
        printf("\nGame Over!");
        printf("\n[PRESS R TO TRY AGAIN!]");
    }
}

void draw_snake() {
    for (int i = 0; i < snake.length; i++) {
        const SnakePart s = snake.parts[i];
        const int x = s.col;
        const int y = s.row;
        if (i != 0) {
            board[y * cols + x] = 'o';
        } else {
            board[y * cols + x] = '@';
        }
    }
}

void add_food() {
    if (food.consumed) {
        while (true) {
            const int x = 1 + rand() % (cols - 2);
            const int y = 1 + rand() % (rows - 2);

            if (board[y * cols + x] != '@' && board[y * cols + x] != 'o') {
                board[y * cols + x] = '+';
                food = (Food){false, x, y};
                break;
            }
        }
    }
}

void check_head(const SnakePart newHead) {
    const int x = newHead.col;
    const int y = newHead.row;
    if (board[y * cols + x] == '#' || board[y * cols + x] == 'o') {
        isGameOver = true;
    } else if (board[y * cols + x] == '+') {
        food.consumed = true;
        score++;
    }
}

void move_snake() {
    if (dx == 0 && dy == 0) return;
    const SnakePart newHead = {snake.parts[0].col + dx, snake.parts[0].row + dy};
    check_head(newHead);
    if (isGameOver) return;

    for (int i = snake.length; i > 0; i--) {
        snake.parts[i] = snake.parts[i - 1];
    }

    if (food.consumed) {
        snake.length++;
    }

    snake.parts[0] = newHead;
}

void new_game() {
    snake = (Snake){{}, 2};
    const SnakePart s1 = {cols / 2, rows / 2};
    const SnakePart s2 = {cols / 2 - 1, rows / 2};
    snake.parts[0] = s1;
    snake.parts[1] = s2;

    food = (Food){false, clamp(cols / 2 + 10, 1, cols - 2), rows / 2};

    isGameOver = false;
    score = 0;
    dx = 0, dy = 0;
}

void read_keyboard() {
    if (!kbhit()) return;

    const int c = getch();
    switch (c) {
        case 'w':
            if (dy != 1) dx = 0, dy = -1;
            break;
        case 's':
            if (dy != -1) dx = 0, dy = 1;
            break;
        case 'a':
            if (dx != 1) dx = -1, dy = 0;
            break;
        case 'd':
            if (dx != -1) dx = 1, dy = 0;
            break;
        case 'r':
            if (isGameOver) new_game();
        case 'x':
            exitProgram = true;
        default:
            break;
    }
}

int main(int argc, char** argv) {
    new_game();

    while (!exitProgram) {
        fill_board();
        draw_snake();
        print_board();
        read_keyboard();
        move_snake();
        add_food();
        Sleep(150);
    }

    return 0;
}