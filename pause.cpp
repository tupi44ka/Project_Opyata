#include <iostream>
#include <Windows.h>
#include <conio.h>
#include "Header.h"

int pause() {
	COORD ps = { 2, 2 };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), ps);
	std::cout << " \033[33mигра на паузе\033[0m " << std::endl;
	while (true)
	{
		if (_getch() == ' ') { return 0; }
	}
}