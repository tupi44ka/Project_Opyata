#pragma once
#include <vector>
#include <Windows.h>

int timer(int& c);
int invitation(int& sizeY, int& sizeX, int& time, bool& fog, bool& lock);
void generation(std::vector<std::vector<bool>>& l);
void move1(COORD& pos, char& hod, std::vector<std::vector<bool>>& lab);
int pause();
int helper();
void loseScreen();
void winScreen();
void keyplayf(std::vector<std::vector<bool>>& l, COORD& k);
std::vector<std::pair< int, int>> bfs(std::vector<std::vector<bool>>& labirint);
