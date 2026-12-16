#include "option2.h"
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <conio.h>
#include <ctime>
#include <windows.h>

int WIDTH1 = 25;
int HEIGHT1 = 10;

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

static bool isHitBoxTriggered(char body) {
    return (body == 'o');
}

int fruitCordX, fruitCordY;
int playerX = 10;
int playerY = 5;
int nextX = playerX;
int nextY = playerY;
int playerTailX[100], playerTailY[100];
int tailLength;
int dirX = 1;
int dirY = 0;

void snake() {
    tailLength = 0;
}

void fruit() {
    fruitCordX = rand() % 23 + 1;
    fruitCordY = rand() % 8 + 1;
}

void option2() {
    srand(time(NULL));

    playerX = 10;
    playerY = 5;

    nextX = 10;
    nextY = 5;

    dirX = 1;
    dirY = 0;

    tailLength = 0;

    for (int i = 0; i < 100; i++) {
        playerTailX[i] = 0;
        playerTailY[i] = 0;
    }

    std::vector<std::vector<char>> board(HEIGHT1, std::vector<char>(WIDTH1));

    fruit();

    system("cls");

    while (true) {

        nextX = playerX + dirX;
        nextY = playerY + dirY;

        for (int y = 0; y < HEIGHT1; y++) {
            for (int x = 0; x < WIDTH1; x++) {
                board[y][x] = ' ';
            }
        }

        for (int x = 0; x < WIDTH1; x++) {
            board[0][x] = '#';
            board[HEIGHT1 - 1][x] = '#';
        }

        for (int y = 0; y < HEIGHT1; y++) {
            board[y][0] = '#';
            board[y][WIDTH1 - 1] = '#';
        }

        if (_kbhit()) {
            char key = _getch();

            if (key == 27) {
                return;
            }

            if (key == 'w') {
                dirY = -1;
                dirX = 0;
            }

            if (key == 's') {
                dirY = 1;
                dirX = 0;
            }

            if (key == 'a') {
                dirX = -1;
                dirY = 0;
            }

            if (key == 'd') {
                dirX = 1;
                dirY = 0;
            }
        }

        int oldX = playerX;
        int oldY = playerY;

        int prevX = playerTailX[0];
        int prevY = playerTailY[0];
        int prev2X, prev2Y;
        playerTailX[0] = oldX;
        playerTailY[0] = oldY;

        for (int i = 1; i < tailLength; i++) {
            prev2X = playerTailX[i];
            prev2Y = playerTailY[i];
            playerTailX[i] = prevX;
            playerTailY[i] = prevY;
            prevX = prev2X;
            prevY = prev2Y;
        }

        if (nextX == fruitCordX && nextY == fruitCordY) {
            tailLength++;
            fruitCordX = rand() % (WIDTH1 - 2) + 1;
            fruitCordY = rand() % (HEIGHT1 - 2) + 1;
        }

        bool printTail = false;
        for (int k = 0; k < tailLength; k++) {
            if (playerTailX[0] == fruitCordX && playerTailY[k] == fruitCordY) {
                std::cout << "o";
                printTail = true;
                break;
            }
        }
        if (!printTail) std::cout << "o";

        if (nextY == fruitCordY && nextX == fruitCordX) {
            std::cout << "O";
        }

        for (int i = 0; i < tailLength; i++) {
            if (nextX == playerTailX[i] && nextY == playerTailY[i]) {
                return;
            }
        }

        if (!checkCollision(nextX, nextY, board)) {
            gotoxy(playerX, playerY);
            std::cout << "  ";

            playerX = nextX;
            playerY = nextY;
        } else {
            return;
        }

        gotoxy(0, 0);

        std::string output;

        for (int y = 0; y < HEIGHT1; y++) {
            for (int x = 0; x < WIDTH1; x++) {
                output += board[y][x];
            }
            output += "\n";
        }

        std::cout << output;

        for (int i = 0; i < tailLength; i++) {
            gotoxy(playerTailX[i], playerTailY[i]);
            std::cout << "o";
        }

        gotoxy(playerX, playerY);
        std::cout << "0";

        gotoxy(fruitCordX, fruitCordY);
        std::cout << "$";

        std::this_thread::sleep_for(std::chrono::milliseconds(115));
    }
}