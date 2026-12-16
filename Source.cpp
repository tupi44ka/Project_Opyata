#include <utility>
#include <iostream>
#include <Windows.h>
#include <chrono>
#include <thread>
#include <conio.h>
#include "Header.h"
#include <vector>

const char* stena = "\xE2\x96\x88";
const char nestena = ' ';
const char* fogg= "\xC2\xB0";
bool fog = false, lock = false;			//туман и ключ
std::vector<std::vector<bool> > labirint;
int sizeX, sizeY;						//размер лабиринта
COORD pos = { 1,1 }, poss = { 1,2 }, cord_printer = { 0,7 }, headpos = { 0,5 }, klutch;

void print();
void reprintt();

int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	Sleep(200);
	HWND hwnd = GetForegroundWindow();
	if (hwnd != NULL) {
		ShowWindow(hwnd, SW_MAXIMIZE);
	}

	std::cout << "\033[?25l"; std::cout << "\033[?1049h\033[?25l";
	int timertime; //время таймера, количество собранных монет
	
	invitation(sizeX, sizeY, timertime, fog, lock); //ну и ещё переменные для выбора
	

	labirint.resize(sizeX);
	for (int i = 0;i < sizeX;i++)
	{
		labirint[i].resize(sizeY, false);
	}

	auto pred = std::chrono::system_clock::now(); //читаем системное время в момент начала
	auto time = std::chrono::system_clock::now();
	
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), headpos);
	std::cout << "       \033[90mTimer\033[0m" << std::flush;

	int secondscount = timertime * 60;
	timer(secondscount);
	generation(labirint);
	sizeX = labirint.size();
	sizeY = labirint.front().size();
	COORD win = { sizeX - 2, sizeY - 1 };//координата выигрышной клетки
	keyplayf(labirint, klutch);
	print();
	while (secondscount>0)
	{
			if (pos.X == klutch.X && pos.Y == klutch.Y) {
				lock = false;
			}
			if (pos.X == win.X && pos.Y == win.Y && lock == false) {
				winScreen();
				Sleep(1000);
				return 0;
			}

			time = std::chrono::system_clock::now(); //каждый вызов сравниваем системное время с предыдущим
			if (time - pred >= std::chrono::seconds(1)) {
				pred = time;
				secondscount--;
				timer(secondscount);
			}
			if (_kbhit()) {
				char key = _getch();
				if (key == ' ') { pause(); }
				move1(pos, key, labirint);
				reprintt();
				
		}
		Sleep(10);
	}

	fog = false;
	print();
	std::vector<std::pair<int, int>> way = bfs(labirint);

	for (auto cell : way)
	{
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { (short)(cell.second * 2), (short)(cell.first + 7) });
		std::cout << "\033[95m##";
	}
	std::cout << "\033[0m";

	
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 21, 2});
	std::cout << "Нажмите клавишу для продолжения" << std::endl;
	Sleep(1000);
	while (_kbhit()) _getch(); 
	_getch();

	
	loseScreen();
}

void reprintt()
{
	short x = pos.Y, y = pos.X;

	int left = min(x, 5);
	int right = min(sizeY - 1 - x, 5);
	int up = min(y, 5);
	int down = min(sizeX - 1 - y, 5);

	int ulx = x - left;
	int uly = y - up;

	for (int i = 0; i <= up + down; i++)
	{
		int Y = uly + i; 

		COORD Pos1 = { (ulx * 2), (Y +7) };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos1);

		for (int k = 0; k <= left + right; k++)
		{
			int X = ulx + k; 
			
			if (Y == y && X == x)
			{
				std::cout << "\033[96m" << "xD";
				
				continue;
			}
			
			if (abs(X - x) + abs(Y -y) > 4 && fog)
			{
				std::cout << "\033[90m" << fogg << fogg;
				continue;
			}
			else if (klutch.Y == X && klutch.X == Y && lock == true)
			{
				std::cout << "\033[33m" << "%-";

				continue;
			}
			else
			{
				if (labirint[Y][X])
				{
					std::cout << "\033[0m" << nestena << nestena;
				}
				else
				{
					std::cout << "\033[90m" << stena << stena;
				}
			}
		}
	}

}
void print()
{
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cord_printer);

	for (int i = 0;i < labirint.size();i++)
	{
		for (int k = 0;k < labirint[0].size();k++)
		{
			if (i == pos.X && k == pos.Y)
			{
				std::cout << "\033[96m" << "xD";
				continue;
			}
			if (abs(i - pos.X) + abs(k - pos.Y) > 4 && fog)
			{
				std::cout << "\033[90m" << fogg << fogg;
			}
			else if (klutch.Y == k && klutch.X == i && lock == true)
			{
				std::cout << "\033[33m" << "%-";

				continue;
			}
			else
			{
				if (labirint[i][k])
				{
					std::cout << nestena << nestena;

				}
				else
				{
					std::cout << "\033[90m" << stena << stena;
				}
			}
		}std::cout << "\n";
	}
}
