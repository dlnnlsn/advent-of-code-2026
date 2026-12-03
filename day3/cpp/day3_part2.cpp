#include <iostream>
#include <vector>

using namespace std;

char get_cell(const vector<string>& grid, int x, int y) {
    if (y < 0) return '.';
    if (y >= grid.size()) return '.';
    if (x < 0) return '.';
    if (x >= grid[y].size()) return '.';
    return grid[y][x];
}

int main() {

    vector<string> grid; 

    string line;
    while (cin >> line) {
        grid.push_back(line);
    }

    int squares = 0;
    
    for (int y1 = 0; y1 < grid.size(); ++y1) {
        for (int x1 = 0; x1 < grid[y1].size(); ++x1) {
            if (grid[y1][x1] == '.') continue;
            for (int y2 = 0; y2 < grid.size(); ++y2) {
                for (int x2 = 0; x2 < grid[y2].size(); ++x2) {
                    if ((y1 == y2) && (x1 == x2)) continue;
                    if (grid[y2][x2] == '.') continue;

                    int x3 = x2 + y2 - y1;
                    int y3 = x1 - x2 + y2;
                    if (get_cell(grid, x3, y3) == '.') continue;

                    int x4 = x1 + y2 - y1;
                    int y4 = x1 - x2 + y1;
                    if (get_cell(grid, x4, y4) == '.') continue;

                    squares++;
                }
            }
        }
    }

    cout << squares/4 << endl;

    return 0;
}
