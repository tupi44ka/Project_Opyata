#include <iostream>
#include <Windows.h>
#include "Header.h"
#include <vector>
#include <cmath>

void move1 (COORD& pos, char& hod, std::vector<std::vector<bool>>& lab) {
	hod = tolower(hod);
	int x = 0;
	int y = 0;
	switch (hod) {
	case('w'):
		x = pos.X - 1;
		y = pos.Y;
		if (x >= 0 && lab[x][y])
		{
			pos.X = x;
		}
		break;
	case('a'):
		x = pos.X;
		y = pos.Y - 1;
		if (y >= 0 && lab[x][y])
		{
			pos.Y = y;
		}
		break;
	case('d'):
		x = pos.X;
		y = pos.Y + 1;
		if (y < (*lab.begin()).size() && lab[x][y])
		{
			pos.Y = y;
		}
		break;
	case('s'):
		x = pos.X + 1;
		y = pos.Y;
		if (x < lab.size() && lab[x][y])
		{
			pos.X = x;
		}
		break;
	}
}