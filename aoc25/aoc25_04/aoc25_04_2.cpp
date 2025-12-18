// Day 04

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Part Two
// Repeat steps in Part One while there are accessible rolls
int main() {
    vector<vector<char>> grid {};
    string input {};
    // Create input grid
    while (getline(cin, input)) {
        grid.push_back(vector<char> (input.begin(), input.end()));
    }
    size_t row_size = grid.size();
    size_t col_size = grid[0].size();

    // Add ring of free space '.' around grid
    for (vector<char>& row : grid) {
        row.insert(row.begin(), '.');
        row.push_back('.');
    }
    grid.insert(grid.begin(), vector<char>(col_size + 2, '.'));
    grid.push_back(vector<char>(col_size + 2, '.'));
    row_size += 2;
    col_size += 2;

    // Create new grid to store grid after removing rolls
    vector<vector<char>> new_grid = grid;
    int removed {};
    int total_removed = 0;
    // Keep removing rolls as long as there are accessible ones
    do {
        removed = 0;
        for (int i = 1; i < row_size - 1; ++i) {
            for (int j = 1; j < row_size - 1; ++j) {
                if (grid[i][j] == '@') {
                    int total_rolls = (grid[i-1][j-1] == '@') + (grid[i-1][j] == '@') + (grid[i-1][j+1] == '@')
                            + (grid[i][j-1] == '@') + (grid[i][j+1] == '@')
                            + (grid[i+1][j-1] == '@') + (grid[i+1][j] == '@') + (grid[i+1][j+1] == '@');
                    if (total_rolls < 4) {
                        new_grid[i][j] = '.';
                        removed++;
                    }
                }
            }
        }
        // cout << removed << endl;
        grid = new_grid;
        total_removed += removed;
    } while (removed > 0);  // stop once no more rolls can be removed (grid no longer changes)

    cout << total_removed << endl;

    return 0;
}
