#include "option7.h"
#include <iostream>
#include <conio.h>
#include <vector>
#include <windows.h>
#include <string>
#include <thread>

int W = 40;
int H = 20;

static void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

struct Cars {
    int x;
    int y;
};

static bool checkCollision(int nextX, int nextY, std::vector<std::vector<char>>& board) {
    if (nextY < 0 || nextY >= board.size() || nextX < 0 || nextX >= board[nextY].size()) {
        return true;
    }
    return board[nextY][nextX] == '#';
}

void option7() {
    srand(time(0));

    system("cls");

    int playerX = 15;
    int playerY = 10;
    int nextX = playerX;
    int nextY = playerY;

    std::vector<std::vector<char>> board(H, std::vector<char>(W));

    std::vector<Cars> enemyCars;
    int spawnTimer = 0;

    while (true) {

        nextX = playerX;
        nextY = playerY;

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                board[y][x] = ' ';
            }
        }

        for (int x = 0; x < W; x++) {
            board[0][x] = '#';
            board[H - 1][x] = '#';
        }

        for (int y = 0; y < H; y++) {
            board[y][0] = '#';
            board[y][W - 1] = '#';
        }

        if (kbhit()) {
            char key = _getch();

            if (key == 27) {
                return;
            }

            if (key == 'a') {
                nextX--;
            }

            if (key == 'd') {
                nextX++;
            }
        }

        spawnTimer++;
        if (spawnTimer >= 20) {
            for (int i = 0; i < 6; i++) {
                Cars newCar;
                newCar.x = 2 + (rand() % (W - 4));
                newCar.y = 1;
                enemyCars.push_back(newCar);
            }
            spawnTimer = 0;
        }

        for (auto it = enemyCars.begin(); it != enemyCars.end(); ) {

            if (spawnTimer % 5 == 0)
            it->y++;

            if (it->y >= H -1) {
                it = enemyCars.erase(it);
            } else {
                board[it->y][it->x] = '#';
                ++it;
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

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                output += board[y][x];
            }
            output += "\n";
        }

        std::cout << output;

        gotoxy(playerX, playerY);
        std::cout << "!";

        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}