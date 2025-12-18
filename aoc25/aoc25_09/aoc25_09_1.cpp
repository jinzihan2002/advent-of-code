// Day 09

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

// Part One
// Iterate over every pair of red tiles and check if rectangle formed has largest area
int main() {
    string in_line {};
    vector<array<int, 2>> coords {};
    while (getline(cin, in_line)) {
        size_t pos = in_line.find(',');
        int col = stoi(in_line.substr(0, pos));
        int row = stoi(in_line.substr(pos + 1));
        coords.push_back(array<int, 2> {row, col});
    }
    size_t num_coords = coords.size();

    long max_area = 0;
    for (int i = 0; i < num_coords - 1; ++i) {
        for (int j = i + 1; j < num_coords; ++j) {
            long width = abs(coords[i][0] - coords[j][0]) + 1;
            long height = abs(coords[i][1] - coords[j][1]) + 1;
            long area = width * height;
            max_area = area > max_area ? area : max_area;
        }
    }
    cout << max_area << endl;

    return 0;
}
