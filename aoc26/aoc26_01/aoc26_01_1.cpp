// 2026 Day 01 Part 1

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    // Hash table to track frequency of IDs
    unordered_map<int, int> ids {};
    string line;
    while (getline(cin, line)) {
        // cout << stoi(line) << '\n';
        ids[stoi(line)]++;
    };

    // Max heap using partial_sort_copy
    vector<pair<int, int>> top3(3);
    std::partial_sort_copy(
        ids.begin(), ids.end(),
        top3.begin(), top3.end(),
        [](const pair<int, int>& a, const pair<int, int>& b) {
            return a.second > b.second;
        }
    );

    int product = 1;
    for (const auto& pair : top3) {
        cout << pair.first << ": " << pair.second << '\n';
        product *= pair.first;
    }
    cout << product << '\n';

    return 0;
}
