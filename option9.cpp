#include "option9.h"
#include <iostream>
#include <conio.h>
#include <thread>
#include <windows.h>
#include <string>
#include <vector>

int W1 = 50;
int H1 = 20;

static void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

static bool checkCollision(int nextX, int nextY, std::vector<std::vector<char>>& board) {
    if (nextY < 0 || nextY >= board.size() || nextX < 0 || nextX >= board[nextY].size()) {
        return true;
    }
    return board[nextY][nextX] == '#';
}

static void injectPipe(std::vector<std::vector<char>>& board, int pipeX, int gapY, int gapHeight) {
    for (int y = 1; y < H1 - 1; y++) {
        if (y < gapY || y >= (gapY + gapHeight)) {
            if (pipeX > 0 && pipeX < W1 - 1) {
                board[y][pipeX] = '#';
            }
        }
    }
}

static bool isHitBoxTriggered(char mapTile) {
    return (mapTile == '#');
}

int gapHeight = 7;

void option9() {
    srand(time(0));

    int pipe1X = W1 - 2;
    int pipe1GapY = 6;

    int pipe2X = (W1 - 2) + (W1 / 2);
    int pipe2GapY = 9;

    int playerX = 15;
    int playerY = 10;

    int nextX = playerX;
    int nextY = playerY;

    float velocityY = 0.0f;
    float gravity = 0.15f;
    float jumpStrength = -0.8f;

    system("cls");

    std::vector<std::vector<char>> board(H1, std::vector<char>(W1));

    while (true) {

        for (int y = 0; y < H1; y++) {
            for (int x = 0; x < W1; x++) {
                board[y][x] = ' ';
            }
        }

        for (int x = 0; x < W1; x++) {
            board[0][x] = '#';
            board[H1 - 1][x] = '#';
        }

        for (int y = 0; y < H1; y++) {
            board[y][0] = '#';
            board[y][W1 - 1] = '#';
        }

        injectPipe(board, pipe1X, pipe1GapY, gapHeight);
        pipe1X--;
        if (pipe1X <= 0) {
            pipe1X = W1 - 2;
            pipe1GapY = 5 + (rand() % 6);
        }

        injectPipe(board, pipe2X, pipe2GapY, gapHeight);
        pipe2X--;
        if (pipe2X <= 0) {
            pipe2X = W1 - 2;
            pipe2GapY = 5 + (rand() % 6);
        }

        if (kbhit()) {
            char key = _getch();

            if (key == ' ') {
                velocityY = jumpStrength;
            } 

            if (key == 27) {
                return;
            }
        }

        if (isHitBoxTriggered(board[(int)playerY][(int)playerX])) {
            return;
        }

        velocityY += gravity;
        nextX = (int)playerX;
        nextY = (int)(playerY + velocityY);

        if (!checkCollision(nextX, nextY, board)) {
            gotoxy((int)playerX, (int)playerY);
            std::cout << "  ";

            playerX = nextX;
            playerY += velocityY;;
        } else {
            velocityY = 0;
        }

        gotoxy(0, 0);

        std::string output;

        for (int y = 0; y < H1; y++) {
            for (int x = 0; x < W1; x++) {
                output += board[y][x];
            }
            output += "\n";
        }

        std::cout << output;

        gotoxy((int)playerX, (int)playerY);
        std::cout << "@";

        std::this_thread::sleep_for(std::chrono::milliseconds(90));
    } 
}