// Day 05

#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

// Part One
// Naive solution, collate all ranges without sorting, and check IDs with all ranges
int main() {
    vector<pair<long, long>> ranges {};
    int fresh_count = 0;
    bool is_first_half = true;
    string input {};
    while (getline(cin, input)) {
        // Switch from processing first to second half of input
        if (input == "") {
            is_first_half = false;
            continue;
        }
        // Create array of ranges
        if (is_first_half) {
            int pos = input.find('-');
            long start = stol(input.substr(0, pos));
            long end = stol(input.substr(pos + 1));
            ranges.push_back(pair<long, long>(start, end));
        }
        // Check if ID is in any range
        else {
            long id = stol(input);
            for (const auto& range : ranges) {
                if ((id >= range.first) && (id <= range.second)) {
                    fresh_count++;
                    break;
                }
            }
        }
    }
    cout << fresh_count << endl;

    return 0;
}
