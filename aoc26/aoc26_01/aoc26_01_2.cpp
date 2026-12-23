// 2026 Day 01 Part 2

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

    // Min heap using partial_sort_copy
    vector<pair<int, int>> bot3(3);
    std::partial_sort_copy(
        ids.begin(), ids.end(),
        bot3.begin(), bot3.end(),
        [](const pair<int, int>& a, const pair<int, int>& b) {
            return a.second < b.second;
        }
    );

    int product = 1;
    for (const auto& pair : bot3) {
        cout << pair.first << ": " << pair.second << '\n';
        product *= pair.first;
    }
    cout << product << '\n';

    return 0;
}
