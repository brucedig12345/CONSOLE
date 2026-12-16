#include "option4.h"
#include <iostream>
#include <windows.h>

void option4() {

    SetConsoleOutputCP(65001);
    system("cls");

    std::cout << "HAPPY BIRTHDAY";
    
    Beep(262, 300);
    Beep(262, 300);
    Beep(294, 600);
    Beep(262, 600);
    Beep(349, 600);
    Beep(330, 2000);

    Sleep(50);
        
    Beep(262, 300);
    Beep(262, 300);
    Beep(294, 600);
    Beep(262, 600);
    Beep(392, 600);
    Beep(349, 2000); 

    Sleep(50);

    Beep(262, 300);
    Beep(262, 300);
    Beep(523, 600);
    Beep(440, 600);
    Beep(349, 600);
    Beep(330, 600);
    Beep(294, 1000);

    Sleep(50);

    Beep(466, 300);
    Beep(466, 300);
    Beep(440, 600);
    Beep(349, 600);
    Beep(392, 600);
    Beep(349, 2200);

    return;
}