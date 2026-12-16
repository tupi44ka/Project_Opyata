#include <iostream>
#include <vector>
#include <string>
#include <Windows.h>
#include <conio.h>
#include "Header.h"
using namespace std;

void winScreen() {
    system("cls");
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);

    vector<string> banner = {
      "#####   ###   #####  #####   ###    ###  ",
      "#   #  #   #  #      #      #   #  #   # ",
      "#   #  #   #  ####   ####   #   #  ##### ",
      "#   #  #   #  #   #  #      #####  #   # ",
      "#   #   ###   ####   #####  #   #  #   # ",
    };

    cout << "\n\n";
    for (int i = 0; i < 5; i++) {
        cout << "\t\t" << banner[i] << "\n";
    }
    cout << "\n\t\tвы сбежали ура!\n\n";
    cout << "\n\t\tнажмите любую клавишу для продолжения\n\n";
    _getch();

    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void loseScreen() {
    system("cls");
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(hConsole, FOREGROUND_RED);

    vector<string> banner = {
      "#####   ###   ####    ###   # # #  #####  #   #  #   #  #####",
      "#   #  #   #  #   #  #   #  # # #  #      #   #  #  ##  #    ",
      "#   #  #   #  ####   #####   ###   ####   #####  # # #  #### ",
      "#   #  #   #  #      #   #  # # #  #      #   #  ##  #  #    ",
      "#   #   ###   #      #   #  # # #  #####  #   #  #   #  #####"
    };

    cout << "\n\n";
    for (int i = 0; i < 5; i++) {
        cout << "\t\t" << banner[i] << "\n";
    }
    cout << "\n\t\tвы остались в лабиринте навсегда.\n\n";
    cout << "\n\t\tнажмите любую клавишу для продолжения\n\n";
    _getch();

    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}