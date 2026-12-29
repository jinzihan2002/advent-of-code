// 2026 Day 03 Part 2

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
    for (size_t i1 = 0; i1 < num_rows - 1; ++i1) {
        for (size_t j1 = 0; j1 < num_cols - 1; ++j1) {
            // Look for upper left corner
            if (grid[i1][j1] == '#') {
                for (size_t i2 = i1; i2 < num_rows; ++i2) {
                    for (size_t j2 = j1 + 1; j2 < num_cols; ++j2) {
                        // Look for arbitrary lower right corner, 
                        // and do parity check for sum of ij indices to be even,
                        // so that other corners do not lie on half-integer indices
                        if (grid[i2][j2] == '#' && ((i1 + i2 + j1 + j2) % 2 == 0)) {
                            // Calculate ij indices of other 2 corners by rotating about midpoint
                            size_t i3 = (i1 + i2 - (j2 - j1)) / 2;
                            size_t j3 = (j1 + j2 + (i2 - i1)) / 2;
                            size_t i4 = (i1 + i2 + (j2 - j1)) / 2;
                            size_t j4 = (j1 + j2 - (i2 - i1)) / 2;
                            // If within grid boundaries, check if corners at indices exist
                            // size_t wraps to very large value if negative
                            if (i3 < num_rows && i4 < num_rows 
                                && j3 < num_cols && j4 < num_cols
                                && grid[i3][j3] == '#' && grid[i4][j4] == '#') {
                                num_squares++;
                            }
                        }
                    }
                }
            }
        }
    }

    cout << num_squares << '\n';

    return 0;
}
