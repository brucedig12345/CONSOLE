#include "option6.h"
#include <iostream>
#include <conio.h>
#include <windows.h>

void option6() {

    int nums = 1000;

    system("cls");

    
    std::cout << "RANDOM NUMBER GEN: Gen number from 0 to 1000, press (R) to gen.";

    while (true) {

        if (kbhit()) {
            char key = _getch();

            if (key == 'r') {

                for (int i = 0; i < 5; i++) {
                    std::cout << rand() % nums << " \n";
                }
            }

            if (key == 27) {
                return;
            }
        }
    }
}