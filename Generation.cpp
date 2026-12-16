#include <iostream>
#include <vector>
#include <random>
#include <ctime>
#include <utility>
#include <algorithm>
#include <Windows.h>
#include <numeric>

std::vector<std::pair<int, int>>dir = {{2, 0}, {0, 2}, {-2, 0}, {0, -2}};
std::mt19937 g(std::random_device{}());

int find(int x,std::vector<int> &p)
{
    return (p[x] == x) ? (x) : (p[x] = find(p[x],p));
}

bool unite(int a, int b, std::vector<int>& sz, std::vector<int>& p)
{
    a = find(a,p);
    b = find(b, p);
    if (a == b)
        return false;
    if (sz[a] > sz[b])
    {

        std::swap(a, b);
    }


    p[a] =b;
    sz[b] += sz[a];
    return true;
}


void generation(std::vector<std::vector<bool>>& l)
{
    if (l.size() % 2 == 0)
    {
        l.resize(l.size() + 1, std::vector<bool>(l.front().size(), false));

    }
    if (l.front().size() % 2 == 0)
    {
        int s = l.front().size() + 1;
        for (auto& x : l)
        {
            x.resize(s);
        }
    }
     std::vector<int> p(l.size() * l.front().size());
    std::vector <int> sz(l.size() * l.front().size(), 1);
    
        std::iota(p.begin(), p.end(), 0);
     

    std::vector<std::pair<int, int>> walls;

    for (int x = 1; x < l.size()-1; x += 2) {
        for (int y = 1; y < l.front().size()-1; y += 2) {
            l[x][y] = true; 

            
            if (x + 2 < l.size()-1) {
                walls.push_back({ x + 1, y });
            }
            
            if (y + 2 < l.front().size()-1) {
                walls.push_back({ x, y + 1 });
            }
        }
    }

    std::shuffle(walls.begin(), walls.end(), g);
    for (auto pos : walls)
    {
        int xx, yy, xxx, yyy;
        if (pos.first % 2 == 0)
        {
            xx = pos.first - 1;
            yy = pos.second;
            xxx = pos.first + 1;
            yyy =pos.second;
        }
        else {           
            xx = pos.first; 
            yy = pos.second - 1;
            xxx = pos.first; 
            yyy = pos.second + 1;
        }
        int c1 = xx * l.front().size()+yy;
        int c2 = xxx * l.front().size() + yyy;
        if (unite(c1, c2, sz, p))
        {
            l[pos.first][pos.second] = true;
        }
        

  }

    (*(l.end() - 2)).back() = true;
}