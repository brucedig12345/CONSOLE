#include <iostream>
#include <conio.h>
#include <windows.h>
#include <thread>
#include <string>
#include <vector>
#include "option.h"

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int main() {

    bool menuScreen = true;

    system("cls");

    while (true) {

		system("cls");

        if (menuScreen) {
            gotoxy(15, 5);
            std::cout << "===============================";
            gotoxy(15, 6);
            std::cout << "          CONSOLE    ";
            gotoxy(15, 7);
            std::cout << "===============================";
            gotoxy(15, 9);
            std::cout << "  ";
            gotoxy(15, 11);
            std::cout << "  ";
            gotoxy(15, 13);
            std::cout << "Choose a wide variety of options from the options list, there are games and demos";
            gotoxy(15, 14);
            std::cout << "to play and interact with. To enter the options list press (ENTER) to proceed.";
            gotoxy(15, 16);
            std::cout << "MADE BY BRUCE DIH                                            ALPHA: VER 0.2.9";

            if (_kbhit()) {
                char menuKey = _getch();
                if (menuKey == 13) {
                    menuScreen = false;
                    option();

                    menuScreen = true;
                    system("cls");
                }
                else if (menuKey == 27) {
                    return 0;
                }
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        return 0;
    }
}
