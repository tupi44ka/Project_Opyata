#include <iostream>
#include <queue>
#include <Windows.h>
#include <utility>
#include <vector>
#include "Header.h"

std::vector<std::pair< int, int>> bfs(std::vector<std::vector<bool>>& labirint)
{
	std::vector<std::pair<int, int>> path;
	std::vector<bool> vis;  // создаем динамический массив для проверки посещения клеток 
	std::vector<int> distance;  // динамический массив для определения расстояния 
	std::queue<std::pair<int, int>> nomeravershin; // создание очереди клеток на проверку 
	nomeravershin.push({ 1, 1 }); // начальная коордитната, с которой начнется проверка 
	vis.resize(labirint.size() * labirint.front().size(), false); // задаем размеры лабиринта
	vis[labirint.front().size() + 1] = true;
	distance.resize(labirint.size() * labirint.front().size(), 0);
	path.resize(labirint.size() * labirint.front().size(), { 1, 1 });
	distance[labirint.front().size() + 1] = 0;

	std::vector<std::pair<int, int>> dvizenie // создание пар координат движения 
	{
		{1, 0}, {-1, 0}, {0, 1}, {0, -1}
	};
	while (!nomeravershin.empty()) // цикл перебирающий все клетки 
	{
		std::pair<int, int> wer = nomeravershin.front(); // копирование координат с начала очереди
		nomeravershin.pop(); // удаление этой координаты

		int sx = wer.first, sy = wer.second; // координаты проверяемой вершины

		for (auto x : dvizenie) // цикл, который будет перебирать все координаты движения 
		{
			int kx = sx + x.first, ky = sy + x.second;
			if (kx >= 0 && ky >= 0 && kx < labirint.size() && ky < labirint.front().size()) // проверка, чтоб не вылезти за границы лабиринта 
			{
				int rew = kx * labirint.front().size() + ky;

				if (labirint[kx][ky] == true && !vis[rew]) // проверяем, стена или не стена 
				{
					nomeravershin.push({ kx, ky });
					distance[rew] = distance[sx * labirint.front().size() + sy] + 1;
					vis[rew] = true;
					path[rew] = { sx, sy };
				}
			}
		}
	}

	std::vector<std::pair< int, int>> way;
	std::pair<int, int> ruud = { labirint.size() - 2, labirint.front().size() - 1 };
	while (ruud != path[ruud.first * labirint.front().size() + ruud.second])
	{
		way.push_back(ruud);
		ruud = path[ruud.first * labirint.front().size() + ruud.second];
	}
	way.push_back(ruud);
	reverse(way.begin(), way.end());
	return way;
}