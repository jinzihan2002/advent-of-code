// Day 03

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <array>

using namespace std;

// Part Two
// Extend Part One to work for general number of digits
auto custom_comp = [](const array<int, 2>& a, const array<int, 2>& b) {
    return a[0] < b[0];
};

int main() {
    string bank {};
    long total_joltage {};     // need at least long to accommodate large total
    // Use max heap to track largest number
    priority_queue<array<int, 2>, vector<array<int, 2>>, decltype(custom_comp)> pq(custom_comp);
    while (getline(cin, bank)) {
        size_t bank_len = bank.length();
        int start_idx = 0;
        long max_joltage = 0;
        // Iterate 12 times instead of just twice
        for (int i = 11; i >= 0; --i) {
            // In general, start after index of previous largest number, end before last i'th element
            for (int j = start_idx; j < bank_len - i; ++j) {
                pq.push(array<int, 2>{bank[j]-48, j});  // ASCII - 48 gives the integer
            }
            int largest = pq.top()[0];  // add largest to the correct digit of the total
            max_joltage += largest * pow(10, i);
            start_idx = pq.top()[1] + 1;
            pq = decltype(pq) {};   // empty the priority queue
            // cout << largest << ' ';
        }
        // cout << endl;
        total_joltage += max_joltage;
    }
    
    cout << total_joltage << endl;

    return 0;
}
