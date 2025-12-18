// Day 03

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <array>

using namespace std;

// Part One
// Using max heap to keep track of largest number in battery bank
auto custom_comp = [](const array<int, 2>& a, const array<int, 2>& b) {
    return a[0] < b[0];
};

int main() {
    string bank {};
    int total_joltage {};
    while (getline(cin, bank)) {
        priority_queue<array<int, 2>, vector<array<int, 2>>, decltype(custom_comp)> pq(custom_comp);
        size_t bank_len = bank.length();
        
        // Get largest number before last element
        for (int i = 0; i < bank_len-1; ++i) {
            pq.push(array<int, 2>{bank[i]-48, i});  // ASCII - 48 gives the integer
        }
        int first = pq.top()[0];
        int first_idx = pq.top()[1];
        // cout << first << ' ' << first_idx << "  ";
        
        pq = decltype(pq) {};   // empty the priority queue
        // Get largest number after first largest to last element
        for (int j = first_idx + 1; j < bank_len; ++j) {
            pq.push(array<int, 2>{bank[j]-48, j});
        }
        // cout << pq.top()[0] << ' ' << pq.top()[1] << endl;

        // Calculate joltage and add to total
        int max_joltage = 10 * first + pq.top()[0];
        total_joltage += max_joltage;
        // cout << max_joltage << endl;
    }
    
    cout << total_joltage << endl;

    return 0;
}
