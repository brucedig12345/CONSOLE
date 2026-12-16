#include "option.h"
#include <iostream>
#include <thread>
#include <string>
#include <vector>
#include <conio.h>
#include <windows.h>
#include "option1.h"
#include "option2.h"
#include "option3.h"
#include "option4.h"
#include "option5.h"
#include "option6.h"
#include "option7.h"
#include "option8.h"
#include "option9.h"
#include "option0.h"

static void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void option() {

    bool menuScreen = true;

    system("cls");

    while (true) {

		system("cls");

        if (menuScreen) {
            gotoxy(15, 4);
            std::cout << "OPTIONS LIST";
            gotoxy(15, 5);
            std::cout << "CHOOSE GAME OR DEMO OPTIONS FROM 1 TO 0";
            gotoxy(15, 7);
            std::cout << "option1 (SHOOTER GAME)";
            gotoxy(15, 8);
            std::cout << "option2 (SNAKE)";
            gotoxy(15, 9);
            std::cout << "option3 (SPACE INVADERS)";
            gotoxy(15, 10);
            std::cout << "option4 (DEMO: HAPPY B.DAY (KINDA BUGGY))";
            gotoxy(15, 11);
            std::cout << "option5 (DEMO: PYRAMID (KINDA BUGGY))";
            gotoxy(15, 12);
            std::cout << "option6 (RANDOM NUMBER GEN)";
            gotoxy(15, 13);
            std::cout << "option7 (CAR DODGER)";
            gotoxy(15, 14);
            std::cout << "option8 (BALL)";
            gotoxy(15, 15);
            std::cout << "option9 (FLAPPY BIRD)";
            gotoxy(15, 16);
            std::cout << "option0 (DEMO: WASD & SHOOTING CONTROLS)";
            gotoxy(15, 18);
            std::cout << "  To choose the Option press the number next to it";
            gotoxy(15, 20);
            std::cout << "  Press (ESC) for main menu";
            gotoxy(15, 22);
            std::cout << "";

            if (_kbhit()) {
                char optKey = _getch();
                if (optKey == 27) {
                    return;
                }

                if (optKey == '1') {
                    option1();
                }

                if (optKey == '2') {
                    option2();
                }

                if (optKey == '3') {
                    option3();
                }

                if (optKey == '4') {
                    option4();
                }

                if (optKey == '5') {
                    option5();
                }

                if (optKey == '6') {
                    option6();
                }

                if (optKey == '7') {
                    option7();
                }

                if (optKey == '8') {
                    option8();
                }

                if (optKey == '9') {
                    option9();
                }

                if (optKey == '0') {
                	option0();
                }
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }
    }
}
