#include <iostream>
#include <vector>

using namespace std;

int main() {

    vector<string> grid; 

    string line;
    while (cin >> line) {
        grid.push_back(line);
    }

    int squares = 0;
    
    for (int start_row = 0; start_row < grid.size(); ++start_row) {
        for (int start_col = 0; start_col < grid[start_row].size(); ++start_col) {
            for (int square_size = 2; square_size <= grid.size() - start_row; ++square_size) {
                int end_row = start_row + square_size - 1;
                int end_col = start_col + square_size - 1;

                if (end_col >= grid[start_row].size()) break;
                if (end_col >= grid[end_row].size()) continue; // Doesn't happen if the grid has even rows
                                                               //
                if (grid[start_row][start_col] == '.') continue;
                if (grid[start_row][end_col] == '.') continue;
                if (grid[end_row][start_col] == '.') continue;
                if (grid[end_row][end_col] == '.') continue;
                squares += 1;
            }
        }
    }

    cout << squares << endl;

    return 0;
}
