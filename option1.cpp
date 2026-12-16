#include "option1.h"
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <conio.h>
#include <windows.h>

int WIDTH = 25;
int HEIGHT = 10;

struct Bullet {
    int x;
    int y;
    char direction;
    bool active;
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

int enemyCordX, enemyCordY;

void enemy() {
    enemyCordX = rand() % 23 + 1;
    enemyCordY = rand() % 8 + 1;
}

int enemyCordX2, enemyCordY2;

void enemy2() {
    enemyCordX2 = rand() % 23 + 1;
    enemyCordY2 = rand() % 8 + 1;
}

int enemyCordX3, enemyCordY3;

void enemy3() {
    enemyCordX3 = rand() % 23 + 1;
    enemyCordY3 = rand() % 8 + 1;
}

void option1() {
    srand(time(NULL));

    enemy();
    enemy2();
    enemy3();

    int playerX = 10;
    int playerY = 5;
    int nextX = playerX;
    int nextY = playerY;
    char facing;

    std::vector<std::vector<char>> board(HEIGHT, std::vector<char>(WIDTH));
    std::vector<Bullet> bullets;

    system("cls");

    while (true) {

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                board[y][x] = ' ';
            }
        }

        for (int x = 0; x < WIDTH; x++) {
            board[0][x] = '#';
            board[HEIGHT - 1][x] = '#';
        }

        for (int y = 0; y < HEIGHT; y++) {
            board[y][0] = '#';
            board[y][WIDTH - 1] = '#';
        }

        if (_kbhit()) {
            char key = _getch();

            if (key == 27) {
                return;
            }

            if (key == 'w') {
                nextY--;
                facing = 'w';
            }

            if (key == 's') {
                nextY++;
                facing = 's';
            }

            if (key == 'a') {
                nextX--;
                facing = 'a';
            }

            if (key == 'd') {
                nextX++;
                facing = 'd';
            }

            if (playerX == enemyCordX && playerY == enemyCordY) {
                return;
            }

            if (playerX == enemyCordX2 && playerY == enemyCordY2) {
                return;
            }

            if (playerX == enemyCordX3 && playerY == enemyCordY3) {
                return;
            }

            if (key == ' ') {
                Bullet newBullet;
                newBullet.x = playerX;
                newBullet.y = playerY;

                if (facing == 'a') {
                    newBullet.x--;
                }

                if (facing == 'd') {
                    newBullet.x++;
                }

                if (facing == 'w') {
                    newBullet.y--;
                }

                if (facing == 's') {
                    newBullet.y++;
                }

                newBullet.direction = facing;
                newBullet.active = true;
                bullets.push_back(newBullet);
            }
        }

        for (size_t i = 0; i < bullets.size(); i++) {
            if (bullets[i].active) {
                gotoxy(bullets[i].x, bullets[i].y);
                std::cout << " ";

                if (bullets[i].direction == 'a')
                    bullets[i].x--;

                if (bullets[i].direction == 'd') 
                    bullets[i].x++;

                if (bullets[i].direction == 'w') 
                    bullets[i].y--;

                if (bullets[i].direction == 's') 
                    bullets[i].y++;

                if (bullets[i].x < 0 || bullets[i].x >= WIDTH || bullets[i].y < 0 || bullets[i].y >= HEIGHT) {
                    bullets[i].active = false;
                    bullets.erase(bullets.begin() + i); i--; 
                }
            }
        }

        for (size_t b = 0; b < bullets.size(); b++) {
            if (!bullets[b].active) continue;
            if (bullets[b].x == enemyCordX && bullets[b].y == enemyCordY) {

                enemy();

                bullets[b].active = false;
                bullets.erase(bullets.begin() + b);
                break;
            }
        }

        for (size_t b = 0; b < bullets.size(); b++) {
            if (!bullets[b].active) continue;
            if (bullets[b].x == enemyCordX2 && bullets[b].y == enemyCordY2) {

                enemy2();

                bullets[b].active = false;
                bullets.erase(bullets.begin() + b);
                break;
            }
        }

        for (size_t b = 0; b < bullets.size(); b++) {
            if (!bullets[b].active) continue;
            if (bullets[b].x == enemyCordX3 && bullets[b].y == enemyCordY3) {

                enemy3();

                bullets[b].active = false;
                bullets.erase(bullets.begin() + b);
                break;
            }
        }

        if (!checkCollision(nextX, nextY, board)) {
            gotoxy(playerX, playerY);
            std::cout << "  ";

            playerX = nextX;
            playerY = nextY;
        } else {
            nextX = playerX;
            nextY = playerY;
        }

        gotoxy(0, 0);

        std::string output;

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                output += board[y][x];
            }
            output += "\n";
        }

        std::cout << output;

        gotoxy(playerX, playerY);
        std::cout << "P";

        for (size_t i = 0; i < bullets.size(); i++) {
            if (bullets[i].active) {
                gotoxy(bullets[i].x, bullets[i].y);
                std::cout << "*";
            }
        }

        gotoxy(enemyCordX, enemyCordY);
        std::cout << "X";

        gotoxy(enemyCordX2, enemyCordY2);
        std::cout << "X";

        gotoxy(enemyCordX3, enemyCordY3);
        std::cout << "X";

        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}