// Day 02

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

using namespace std;

// Part One
// Use long for sum and total_sum! Else will overflow
// Could have also just iterated over all numbers in ranges
int main() {
    long total_sum {};

    string input {};
    getline(cin, input);
    stringstream ss(input);
    vector<array<string, 2>> input_arr;
    // Process input one line at a time to get start ID and end ID in string form
    while (getline(ss, input, ',')) {
        int pos = input.find('-');
        string start = input.substr(0, pos);
        string end = input.substr(pos + 1);
        int start_len = start.length();
        int end_len = end.length();
        cout << start << ' ' << end << ' ' << start_len << ' ' << end_len << endl;

        // If both lengths are odd, all IDs valid
        if ((start_len == end_len) && (end_len % 2)) {
            cout << 0 << '\n' << endl;
            continue;
        }

        int half_len = end_len / 2;
        int start_id_half {};
        int end_id_half {};
        int temp_id_half {};
        // Multiplier for sum of AP later
        int multiplier = pow(10, half_len) + 1;
        
        // If start ID is odd length, its half is 10^(half_len-1), 
        // else if the first half is smaller than the second half it is the first half +1, 
        // else it is the first half
        if (start_len % 2) {
            start_id_half = pow(10, half_len - 1);
        } else {
            start_id_half = stoi(start.substr(0, half_len));
            temp_id_half = stoi(start.substr(half_len));
            if (start_id_half < temp_id_half) {
                start_id_half++;
            }
        }
        
        // If end ID is odd length, its half is 10^(half_len)-1, 
        // else if the first half is larger than the second half it is the first half -1, 
        // else it is the first half
        if (end_len % 2) {
            end_id_half = pow(10, half_len) - 1;
        } else {
            end_id_half = stoi(end.substr(0, half_len));
            temp_id_half = stoi(end.substr(half_len));
            if (end_id_half > temp_id_half) {
                end_id_half--;
            }
        }
        
        // If start_id_half > end_id_half, all valid
        if (start_id_half > end_id_half) {
            cout << start_id_half << ' ' << end_id_half << ' ' << 0 << '\n' << endl;
            continue;
        }
        
        // Sum of AP from start_id_half to end_id_half
        long sum = (end_id_half - start_id_half + 1) * (end_id_half + start_id_half) / 2;
        sum *= multiplier;  // Multiply with multiplier to get full sum of invalid IDs
        total_sum += sum;

        cout << start_id_half << ' ' << end_id_half << ' ' << multiplier << ' ' << sum << '\n' << endl;
    }
    cout << total_sum << endl;
    
    return 0;
}
