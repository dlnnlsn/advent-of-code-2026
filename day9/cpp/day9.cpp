#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

enum Direction {
    NORTH = 1,
    SOUTH = 2,
    EAST  = 4,
    WEST  = 8
};

const string symbols = "#..|.LF..J7.-...";
const int costs[] = { 0, 0, 0, 2, 0, 11, 5, 0, 0, 13, 7, 0, 3, 0, 0, 0 };

constexpr int direction_mask(const char symbol) {
    for (int i = 0; i < 16; ++i) {
        if (symbols[i] == symbol) return i;
    }
    return 0;
}

constexpr Direction opposite_direction(const Direction direction) {
    switch (direction) {
        case Direction::NORTH: return Direction::SOUTH;
        case Direction::SOUTH: return Direction::NORTH;
        case Direction::EAST:  return Direction::WEST;
        case Direction::WEST:  return Direction::EAST;
        default: return Direction::NORTH;
    }
}

constexpr pair<int, int> direction_offset(Direction direction) {
    switch (direction) {
        case Direction::NORTH: return { -1,  0 };
        case Direction::SOUTH: return {  1,  0 };
        case Direction::EAST:  return {  0,  1 };
        case Direction::WEST:  return {  0, -1 };
        default: return { 0, 0 };
    }
}

class Grid {
private:
    int rows = 0;
    int columns = 0;
    vector<string> cells;
    vector<vector<int>> possible_directions;
    vector<vector<int>> forced_directions;
    stack<pair<int, int>> update_stack;

    void initialize_cell(int row, int col) {
        char entry = cells[row][col];
        if (entry == '.') return;

        forced_directions[row][col] = possible_directions[row][col]
                                    = direction_mask(entry);

        update_stack.push({ row, col });
    }

    bool check_bounds(int row, int col) {
        if (row < 0) return false;
        if (row >= rows) return false;
        if (col < 0) return false;
        if (col >= columns) return false;

        return true;
    }

    void remove_possible_direction(int row, int col, Direction direction) {
        if (!check_bounds(row, col)) return;

        possible_directions[row][col] &= ~direction;
        if (symbols[possible_directions[row][col]] == '.') return;

        if (cells[row][col] != '.') return; 
        cells[row][col] = symbols[possible_directions[row][col]];
        forced_directions[row][col] = possible_directions[row][col];
        update_stack.push({ row, col });
    }

    void add_forced_direction(int row, int col, Direction direction) {
        if (!check_bounds(row, col)) return;

        forced_directions[row][col] |= direction;

        if (cells[row][col] != '.') return;
        if (symbols[forced_directions[row][col]] == '.') return;
        cells[row][col] = symbols[forced_directions[row][col]];
        possible_directions[row][col] = forced_directions[row][col];
        update_stack.push({ row, col });
    }

public:
    void add_row(string row) {
        if (rows == 0) {
            columns = row.size();
        }

        if (row.size() != columns) {
            throw "Incorrect row length";
        }
        cells.push_back(row);
        possible_directions.emplace_back(columns, 15);
        forced_directions.emplace_back(columns, 0);

        for (int col = 0; col < columns; ++col) {
            initialize_cell(rows, col);
        }

        ++rows;
    }

    void initialize_borders() {
        for (int row = 0; row < rows; ++row) {
            remove_possible_direction(row, 0, Direction::WEST);
            remove_possible_direction(row, columns - 1, Direction::EAST);
        }

        for (int col = 0; col < columns; ++col) {
            remove_possible_direction(0, col, Direction::NORTH);
            remove_possible_direction(rows - 1, col, Direction::SOUTH);
        }
    }

    void update_cells() {
        while (!update_stack.empty()) {
            const auto [row, col] = update_stack.top();
            update_stack.pop();

            const int directions = possible_directions[row][col];

            for (const Direction direction : { Direction::NORTH, Direction::SOUTH, Direction::EAST, Direction::WEST }) {
                auto&& [row_change, col_change] = direction_offset(direction);
                const Direction opposite = opposite_direction(direction);
                if (directions & direction) {
                    add_forced_direction(row + row_change, col + col_change, opposite);
                }
                else {
                    remove_possible_direction(row + row_change, col + col_change, opposite);
                }
            }
        }
    }

    void print() {
        for (const string& row : cells) {
            cout << row << endl;
        }
    }

    long long int printing_time() {
        long long int total = 0;
        for (int row = 0; row < rows; ++row) {
            long long int position_factor = row + 1;
            for (int col = 0; col < columns; ++col) {
                if (cells[row][col] != '.') {
                    total += position_factor * costs[possible_directions[row][col]];
                }
                position_factor += 1000; 
            }
        }
        return total;
    }
};

int main() {

    Grid grid;

    string line;
    while (cin >> line) {
        grid.add_row(line);
    }

    grid.initialize_borders();
    grid.update_cells();
    
    cout << grid.printing_time() << endl;

    return 0;
}
