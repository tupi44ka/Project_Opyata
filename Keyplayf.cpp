#include <random>
#include <vector>
#include <Windows.h>
#include "Header.h"

void keyplayf(std::vector<std::vector<bool>>& l, COORD& klutch) {
	std::mt19937 gen(std::random_device{}());   

	std::uniform_int_distribution<int> distRow(1, (int)l.size() - 2);
	std::uniform_int_distribution<int> distCol(1, (int)l.front().size() - 2);

	int x, y;
	do {
		x = distRow(gen);   
		y = distCol(gen);
	} while (!l[x][y] || (x == 1 && y == 1));  

	klutch = { (short)x, (short)y };
}