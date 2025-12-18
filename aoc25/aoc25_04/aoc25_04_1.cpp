// Day 04

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Part One
// Iterate over grid, checking neighbouring 8 elements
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

    int accessible = 0;
    for (int i = 1; i < row_size - 1; ++i) {
        for (int j = 1; j < row_size - 1; ++j) {
            // For each roll, check surrounding 8 elements for rolls
            if (grid[i][j] == '@') {
                int total_rolls = (grid[i-1][j-1] == '@') + (grid[i-1][j] == '@') + (grid[i-1][j+1] == '@')
                        + (grid[i][j-1] == '@') + (grid[i][j+1] == '@')
                        + (grid[i+1][j-1] == '@') + (grid[i+1][j] == '@') + (grid[i+1][j+1] == '@');
                if (total_rolls < 4) {
                    accessible++;
                }
            }
        }
    }
    // for (int i = 1; i < row_size-1; ++i) {
    //     for (int j = 1; j < col_size-1; ++j) {
    //         cout << grid[i][j];
    //     }
    //     cout << '\n';
    // }
    cout << accessible << endl;

    return 0;
}
