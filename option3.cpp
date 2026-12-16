#include "option3.h"
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <conio.h>
#include <windows.h>

int WIDTH3 = 50;
int HEIGHT3 = 15;

struct Bullet {
    int x;
    int y;
    bool active;
};

struct Enemy {
    int x;
    int y;
    bool alive;
};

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

void option3() {

    int playerX = 15;
    int playerY = 10;
    int nextX = playerX;
    int nextY = playerY;
    std::vector<Bullet> bullets;

    std::vector<std::vector<char>> board(HEIGHT3, std::vector<char>(WIDTH3));

    const int ROWS = 2;
    const int COLS = 6;
    Enemy invaders[ROWS][COLS];
    int enemyDirection = 1;
    unsigned long gameClock = 0;
    int botSpeed = 6;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            invaders[r][c].x = 5 + (c * 6);
            invaders[r][c].y = 2 + (r * 2);
            invaders[r][c].alive = true;
        }
    }

    system("cls");

    while (true) {

        nextX = playerX;
        nextY = playerY;

        for (int y = 0; y < HEIGHT3; y++) {
            for (int x = 0; x < WIDTH3; x++) {
                board[y][x] = ' ';
            }
        }

        for (int x = 0; x < WIDTH3; x++) {
            board[0][x] = '#';
            board[HEIGHT3 - 1][x] = '#';
        }

        for (int y = 0; y < HEIGHT3; y++) {
            board[y][0] = '#';
            board[y][WIDTH3 - 1] = '#';
        }

        gameClock++;
        bool hitEdge = false;

        if (gameClock % botSpeed == 0) {
            for (int r = 0; r < ROWS; r++) {
                for (int c = 0; c < COLS; c++) {
                    if (!invaders[r][c].alive) continue;
                    int nextEnemyX = invaders[r][c].x + enemyDirection;
                    if (nextEnemyX >= WIDTH3 - 2 || nextEnemyX <= 1) {
                        hitEdge = true;
                    }
                }
            }

            if (hitEdge) {
                enemyDirection *= -1;
                for (int r = 0; r < ROWS; r++) {
                    for (int c = 0; c < COLS; c++) {
                        invaders[r][c].y++;
                    }
                }
            } else {
                for (int r = 0; r < ROWS; r++) {
                    for (int c = 0; c < COLS; c++) {
                        invaders[r][c].x += enemyDirection;
                    }
                }
            }
        }

        if (_kbhit()) {
            char key = _getch();

            if (key == 27) {
                return;
            }

            if (key == 'w') {
                nextY--;
            }

            if (key == 's') {
                nextY++;
            }

            if (key == 'a') {
                nextX--;
            }

            if (key == 'd') {
                nextX++;
            }

            if (key == ' ') {
                Bullet newBullet;
                newBullet.x = playerX;
                newBullet.y = playerY;
                newBullet.active = true;
                bullets.push_back(newBullet);
            }
        }

        for (size_t i = 0; i < bullets.size(); i++) {
            if (bullets[i].active) {
                gotoxy(bullets[i].x, bullets[i].y);
                std::cout << " ";

                bullets[i].y--;
                if (bullets[i].y < 0) {
                    bullets[i].active = false;
                    bullets.erase(bullets.begin() + i); i--;
                }
            }
        }

        for (size_t b = 0; b < bullets.size(); b++) {
            if (!bullets[b].active) continue;
            for (int r = 0; r < ROWS; r++) {
                for (int c = 0; c < COLS; c++) {
                    if (!invaders[r][c].alive) continue;
                    if (bullets[b].x == invaders[r][c].x && bullets[b].y == invaders[r][c].y) {
                        invaders[r][c].alive = false;
                        bullets[b].active = false;
                        break;
                    }
                }
                if (!bullets[b].active) break;
            }
        }

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (!invaders[r][c].alive) continue;
                if (invaders[r][c].y == playerY && (invaders[r][c].x == playerX || invaders[r][c].x == playerX + 1 || invaders[r][c].x == playerX + 2)) {
                    return;
                }
                if (invaders[r][c].y >= HEIGHT3 - 2) {
                    return;
                }
            }
        }

        bool allDead = true;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (invaders[r][c].alive) {
                    allDead = false;
                }
            }
        }

        if (allDead) {
            enemyDirection = 1;

            for (int r = 0; r < ROWS; r++) {
                for (int c = 0; c < COLS; c++) {
                    invaders[r][c].x = 5 + (c * 6);
                    invaders[r][c].y = 2 + (r * 2);
                    invaders[r][c].alive = true;
                }
            }
        }

        if (!checkCollision(nextX, nextY, board)) {
            gotoxy(playerX, playerY);
            std::cout << "  ";

            playerX = nextX;
            playerY = nextY;
        }

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (invaders[r][c].alive) {
                    board[invaders[r][c].y][invaders[r][c].x] = 'X';
                }
            }
        }

        gotoxy(0, 0);

        std::string output;

        for (int y = 0; y < HEIGHT3; y++) {
            for (int x = 0; x < WIDTH3; x++) {
                output += board[y][x];
            }
            output += "\n";
        }

        std::cout << output;

        gotoxy(playerX, playerY);
        std::cout << "^";

        for (size_t i = 0; i < bullets.size(); i++) {
            if (bullets[i].active) {
                gotoxy(bullets[i].x, bullets[i].y);
                std::cout << "*";
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}