#include "option0.h"
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <string>
#include <thread>
#include <vector>

int WIDTH4 = 50;
int HEIGHT4 = 20;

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

void option0() {

	int playerX = 15;
	int playerY = 10;

	int nextX = playerX;
	int nextY = playerY;

	char facing = 'w';

	std::vector<std::vector<char>> board(HEIGHT4, std::vector<char>(WIDTH4));

	std::vector<Bullet> bullets;

	system("cls");

	while (true) {

		nextX = playerX;
		nextY = playerY;

		for (int y = 0; y < HEIGHT4; y++) {
			for (int x = 0; x < WIDTH4; x++) {
				board[y][x] = ' ';
			}
		}

		for (int x = 0; x < WIDTH4; x++) {
			board[0][x] = '#';
			board[HEIGHT4 - 1][x] = '#';
		}

		for (int y = 0; y < HEIGHT4; y++) {
			board[y][0] = '#';
			board[y][WIDTH4 - 1] = '#';
		}

		if (kbhit()) {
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

			if (key == ' ') {
				Bullet newBullet;
				newBullet.x = playerX;
				newBullet.y = playerY;

				if (facing == 'a') 
					newBullet.x--;
				

				if (facing == 'd') 
					newBullet.x++;
				

				if (facing == 'w') 
					newBullet.y--;
				

				if (facing =='s') 
					newBullet.y++;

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

				if (bullets[i].x < 0 || bullets[i].x >= WIDTH4 || bullets[i].y < 0 || bullets[i].y >= HEIGHT4) {
					bullets[i].active = false;
					bullets.erase(bullets.begin() + i); i--;
				}
			}
		}

		if (!checkCollision(nextX, nextY, board)) {
			gotoxy(playerX, playerY);
			std::cout << "  ";

			playerX = nextX;
			playerY = nextY;
		}

		gotoxy(0, 0);

		std::string output;

		for (int y = 0; y < HEIGHT4; y++) {
			for (int x = 0; x < WIDTH4; x++) {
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

		std::this_thread::sleep_for(std::chrono::milliseconds(30));	
	}
}
