#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <cstdlib>
#include <utility>
#include "Header.h"

std::pair <int,int> mmax() {
    HANDLE cons = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD maxsize = GetLargestConsoleWindowSize(cons);

    if (maxsize.X > 0 && maxsize.Y > 0) {
        SetConsoleScreenBufferSize(cons, maxsize);


        SMALL_RECT r = {
            0,
            0,
            static_cast<SHORT>(maxsize.X - 1),
            static_cast<SHORT>(maxsize.Y - 1)
        };
        SetConsoleWindowInfo(cons, TRUE, &r);
    }

    CONSOLE_SCREEN_BUFFER_INFO si;
    if (GetConsoleScreenBufferInfo(cons, &si)) {
        int c = si.srWindow.Right - si.srWindow.Left + 1;
        int r = si.srWindow.Bottom - si.srWindow.Top + 1;
      
	   return {r,c};
    }
	else
	{
		return{ 25,25 };
	}

   
}
int invitation(int& sizeY, int& sizeX, int& time, bool& fog, bool& lock) {
	int klavisha;
start:
	std::cout << "\033[1;4;95mДобро пожаловать в удивительный консольный лабиринт!\n\033[0m" << std::endl;

	std::cout << "Хотите прочитать правила?" << std::endl;
	std::cout << "\033[90m[Y]Да   [N]Нет\033[0m\n" << std::endl;
rules:
	klavisha = tolower(_getch());
	switch (klavisha)
	{
	case 'y': {
		helper();
		goto start;
		break;
	}
	case 'n': {
		break;
	}
	default: {
		goto rules;
	}
	}
	std::cout << "\033[4;90mСТАНДАРТНЫЕ НАСТРОЙКИ\n\033[0m" << std::endl;
	std::cout << "Выберите размер поля:" << std::endl;
	std::cout << "\033[32m[1]25x25\033[0m, \033[36m[2]30x50\033[0m, \033[33m[3]36x80\033[0m, \033[31m[4]МАКСИМУМ\033[0m" << std::endl;
vvod1:
	klavisha = _getch();
	switch (klavisha)
	{
	case '1': {
		sizeY = 25; sizeX = 25;
		break;
	}
	case '2': {
		sizeY = 30; sizeX = 50;
		break;
	}
	case '3': {
		sizeY = 36; sizeX = 80;
		break;
	}
	case '4': {
		sizeY = INT_MAX; sizeX =INT_MAX;
		
		break;
	}
	default: {
		goto vvod1;
	}
	}

	std::pair<int, int> maxxz = mmax();
	maxxz.first -= 10;
	maxxz.second /= 2;
	maxxz.second -= 5;
	sizeY = min(sizeY, maxxz.first);
	sizeX = min(sizeX, maxxz.second);


	std::cout << "\033[90mВыбран размер:" << sizeY << 'x' << sizeX << "\n\033[0m" << std::endl;

	std::cout << "Выберите время таймера:" << std::endl;
	std::cout << "\033[31m[1]1 минута\033[0m, \033[33m[2]3 минуты\033[0m, \033[36m[3]5 минут\033[0m, \033[32m[4]10 минут\033[0m" << std::endl;
vvod2:
	klavisha = _getch();
	switch (klavisha)
	{
	case '1': {
		time = 1;
		std::cout << "\033[90mВыбрано время:" << time << " минут" << "\n\033[0m" << std::endl;
		break;
	}
	case '2': {
		time = 3;
		std::cout << "\033[90mВыбрано время:" << time << " минут" << "\n\033[0m" << std::endl;
		break;
	}
	case '3': {
		time = 5;
		std::cout << "\033[90mВыбрано время:" << time << " минут" << "\n\033[0m" << std::endl;
		break;
	}
	case '4': {
		time = 10;
		std::cout << "\033[90mВыбрано время:" << time << " минут" << "\n\033[0m" << std::endl;
		break;
	}
	default: {
		goto vvod2;
	}
	}

	std::cout << "\033[4;90mВЫБОР МОДИФИКАТОРОВ\n\033[0m" << std::endl;

	std::cout << "Туман войны?" << std::endl;
	std::cout << "\033[31m[Y]Да   \033[32m[N]Нет\033[0m" << std::endl;
vvod3:
	klavisha = tolower(_getch());
	switch (klavisha)
	{
	case 'y': {
		fog = true;
		std::cout << "\033[90mВыбран режим тумана войны\033[0m\n" << std::endl;
		break;
	}
	case 'n': {
		fog = false;
		std::cout << "\033[90mВыбран стандартный режим\033[0m\n" << std::endl;
		break;
	}
	default: {
		goto vvod3;
	}
	}

	std::cout << "Запертый выход?" << std::endl;
	std::cout << "\033[31m[Y]Да   \033[32m[N]Нет\033[0m" << std::endl;
vvod4:
	klavisha = tolower(_getch());
	switch (klavisha)
	{
	case 'y': {
		lock = true;
		std::cout << "\033[90mВыбран режим запертого выхода\033[0m\n" << std::endl;
		break;
	}
	case 'n': {
		lock = false;
		std::cout << "\033[90mВыбран стандартный режим\033[0m\n" << std::endl;
		break;
	}
	default: {
		goto vvod4;
	}
	}
	std::cout << "\033[35mНачать игру?\033[0m" << std::endl;
	std::cout << "\033[90m[Y]Да   [N]Нет\033[0m\n" << std::endl;
	strt:
	klavisha = tolower(_getch());
	switch (klavisha)
	{
	case 'y': {
		break;
	}
	case 'n': {
		system("cls");
		goto start;
		break;
	}
	default: {
		goto strt;
	}
	}
	system("cls");
	return 0;
}