#include "option5.h"
#include <iostream>
#include <windows.h>

using namespace std;

void option5() {
    system("cls");

    for (int i = 1; i <= 10; i++) {

        for (int j = 1; j <= 10 - i; j++) {
            cout << " ";
        }

        for (int o = 1; o <= i; o++) {
            cout << "X ";
        }

        cout << endl;
    }

    Beep(250, 1200);
    Beep(300, 1200);
    Beep(350, 1200);
    Beep(400, 1200);

    return;
}