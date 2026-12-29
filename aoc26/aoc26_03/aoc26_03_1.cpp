// 2026 Day 03 Part 1

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    vector<vector<char>> grid {};
    string input {};
    while (getline(cin, input)) {
        grid.emplace_back(input.begin(), input.end());
    }

    int num_squares = 0;

    size_t num_rows = grid.size();
    size_t num_cols = grid[0].size();
    for (size_t i = 0; i < num_rows - 1; ++i) {
        for (size_t j = 0; j < num_cols - 1; ++j) {
            // cout << grid[i][j] << ' ';
            
            // Look for upper left corner
            if (grid[i][j] == '#') {
                size_t i2 = i + 1;
                size_t j2 = j + 1;
                while (i2 < num_rows && j2 < num_cols) {
                    // Look for lower right diagonal corner, 
                    // then look for lower corner and right corner
                    if (grid[i2][j2] == '#' && grid[i2][j] == '#' && grid[i][j2] == '#') {
                        num_squares++;
                    }
                    i2++;
                    j2++;
                }
            }
        }
        // cout << '\n';
    }

    cout << num_squares << '\n';

    return 0;
}
