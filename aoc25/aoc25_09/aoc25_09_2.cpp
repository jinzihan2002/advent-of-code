// Day 09

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

// Part Two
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

    return 0;
}
