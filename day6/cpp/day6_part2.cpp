#include <array>
#include <iostream>
#include <cmath>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {

    unordered_map<int, array<int, 4>> neighbours;
    unordered_map<int, int> degree;
    vector<int> node_ids;

    string line;

    while (cin >> line) {
        int node = 0;
        int index = 0;
        while (index < line.size() && line[index] != '-') {
            node *= 10;
            node += line[index] - '0';
            ++index;
        }

        if (neighbours.count(node) == 0) {
            neighbours[node] = array<int, 4>();
            degree[node] = 0;
            node_ids.push_back(node);
        }

        ++index;
        while (index < line.size()) {
            int neighbour = 0;
            while (index < line.size() && line[index] != ',') {
                neighbour *= 10;
                neighbour += line[index] - '0';
                ++index;
            }

            bool already_in_graph = false;
            for (int i = 0; i < degree[node]; ++i) {
                already_in_graph |= (neighbours[node][i] == neighbour);
            }

            if (already_in_graph) {
                ++index;
                continue;
            }

            neighbours[node][degree[node]++] = neighbour;

            if (neighbours.count(neighbour) == 0) {
                neighbours[neighbour] = array<int, 4>();
                degree[neighbour] = 0;
                node_ids.push_back(neighbour);
            }

            neighbours[neighbour][degree[neighbour]++] = node;

            ++index;
        }
    }

    int grid_size = sqrt(neighbours.size());

    array<array<int, 100>, 100> grid;

    int corner = -1;

    for (const int node : node_ids) {
        if (degree[node] == 2) {
            corner = node;
            break;
        }
    }

    grid[0][0] = corner;
    grid[0][1] = neighbours[corner][0];

    for (int col = 2; col < grid_size; ++col) {
        for (int i = 0; i < degree[grid[0][col - 1]]; ++i) {
            int neighbour = neighbours[grid[0][col - 1]][i];
            if (neighbour == grid[0][col - 2]) continue;
            if (degree[neighbour] == 4) continue;
            grid[0][col] = neighbour;
        }
    }

    for (int row = 0; row < grid_size - 1; ++row) {
        for (int col = 0; col < grid_size; ++col) {
            for (int i = 0; i < degree[grid[row][col]]; ++i) {
                int neighbour = neighbours[grid[row][col]][i];
                if (row > 0 && neighbour == grid[row - 1][col]) continue;
                if (col > 0 && neighbour == grid[row][col - 1]) continue;
                if (col < grid_size - 1 && neighbour == grid[row][col + 1]) continue;
                grid[row + 1][col] = neighbour;
            }
        }
    }

    double coeffs[3][3];
    double target[3];

    for (int y = 0; y < grid_size; ++y) {
        for (int x = 0; x < grid_size; ++x) {
            int id = grid[y][x];
            if (id == 2026) {
                target[0] = x;
                target[1] = y;
                target[2] = 1;
                continue;
            }
            if (id < 0) continue;
            if (id > 3) continue;
            coeffs[0][id - 1] = x;
            coeffs[1][id - 1] = y;
            coeffs[2][id - 1] = 1;
        }
    }

    for (int row = 0; row < 3; ++row) {
        if (coeffs[row][row] == 0) {
            for (int swap_row = row + 1; swap_row < 3; ++swap_row) {
                if (coeffs[swap_row][row] == 0) continue;
                for (int col = 0; col < 3; ++col) {
                    int tmp = coeffs[row][col];
                    coeffs[row][col] = coeffs[swap_row][col];
                    coeffs[swap_row][col] = tmp;
                    tmp = target[row];
                    target[row] = target[swap_row];
                    target[swap_row] = tmp;
                }
                break;
            }
        }
        double leading_entry = coeffs[row][row];
        for (int col = row; col < 3; ++col) {
            coeffs[row][col] /= leading_entry;
        }
        target[row] /= leading_entry;

        for (int other_row = 0; other_row < 3; ++other_row) {
            if (other_row == row) continue;
            leading_entry = coeffs[other_row][row];
            for (int col = 0; col < 3; ++col) {
                coeffs[other_row][col] -= leading_entry * coeffs[row][col];
            }
            target[other_row] -= leading_entry * target[row];
        }
    }

    double x = 47 * target[0] + 29 * target[1] + 56 * target[2];
    double y = 30 * target[0] + 59 * target[1] + 35 * target[2];

    cout << grid[grid_size / 2][grid_size / 2] << endl;
    cout << x << "\t" << y << endl;

    return 0;
}
