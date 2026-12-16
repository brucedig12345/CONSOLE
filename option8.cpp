#include "option8.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <string>
#include <thread>

int WIDTH2 = 50;
int HEIGHT2 = 20;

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

void option8() {

    int ballX = 15;
    int ballY = 10;

    int dirX = 1;
    int dirY = 1;

    int nextX = ballX + dirX;
    int nextY = ballY + dirY;

    std::vector<std::vector<char>> board(HEIGHT2, std::vector<char>(WIDTH2));

    system("cls");

    while (true) {

        nextX = ballX + dirX;
        nextY = ballY + dirY;

        std::cout << "BALL";

        for (int y = 0; y < HEIGHT2; y++) {
            for (int x = 0; x < WIDTH2; x++) {
                board[y][x] = ' ';
            }
        }

        for (int x = 0; x < WIDTH2; x++) {
            board[0][x] = '#';
            board[HEIGHT2 - 1][x] = '#';
        }

        for (int y = 0; y < HEIGHT2; y++) {
            board[y][0] = '#';
            board[y][WIDTH2 - 1] = '#';
        }

        if (kbhit()) {
            char key = _getch();

            if (key == 27) {
                return;
            }
        } 

        if (!checkCollision(nextX, nextY, board)) {
            gotoxy(ballX, ballY);
            std::cout << "  ";

            ballX = nextX;
            ballY = nextY;
        } else {
            if (checkCollision(nextX, nextY, board)) {
                dirX = -dirX;

                if (std::rand() % 10 < 3) {
                    dirY = -dirY;
                }
            }

            if (checkCollision(nextX, nextY, board)) {
                dirY = -dirY;

                if (std::rand() % 10 < 3) {
                    dirX = -dirX;
                }
            }
        }

        gotoxy(0, 0);

        std::string output;

        for (int y = 0; y < HEIGHT2; y++) {
            for (int x = 0; x < WIDTH2; x++) {
                output += board[y][x];
            }
            output += "\n";
        }

        std::cout << output;

        gotoxy(ballX, ballY);
        std::cout << "0";

        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}