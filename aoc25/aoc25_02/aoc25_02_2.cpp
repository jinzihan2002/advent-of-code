// Day 02

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

using namespace std;

// Part Two
// Iterate over all numbers in ranges, and use repeated substring pattern
int main() {
    string input {};
    getline(cin, input);
    stringstream ss(input);
    long total_sum {};

    while (getline(ss, input, ',')) {
        int pos = input.find('-');
        long start_id = stol(input.substr(0, pos));
        long end_id = stol(input.substr(pos + 1));
        for (long id_int = start_id; id_int <= end_id; id_int++) {
            string id_str = to_string(id_int);

            // Repeated substring pattern (Leetcode 459)
            string double_str = id_str + id_str;
            size_t found_idx = double_str.find(id_str, 1);
            if (found_idx < id_str.length()) {
                total_sum += id_int;
            }
            
            // // Trying to find repeated numbers - failed for single digit numbers
            // int id_len = id_str.length();

            // for (int reps = 1; reps * reps <= id_len; ++reps) {
            //     // If not divisible, continue
            //     if (id_len % reps) {
            //         continue;
            //     }
            //     int sub_len = id_len / reps;
            //     long divisor {};
            //     int exponent {};
            //     for (int i = 0; i < sub_len; ++i) {
            //         divisor += pow(10, exponent);
            //         exponent += reps;
            //     }

            //     // If divisible, ID has repetition and is invalid, add to total and break
            //     if (!(id_int % divisor)) {
            //         total_sum += id_int;
            //         cout << id_int << ' ' << sub_len << ' ' << divisor << endl;
            //         break;
            //     }

            //     // If no repetitions, continue
            //     if (reps == 1) {
            //         continue;                    
            //     }

            //     // Perform same check for corresponding factor
            //     divisor = 0;
            //     exponent = 0;
            //     for (int i = 0; i < reps; ++i) {
            //         divisor += pow(10, exponent);
            //         exponent += sub_len;
            //     }
            //     if (!(id_int % divisor)) {
            //         total_sum += id_int;
            //         cout << id_int << ' ' << reps << ' ' << divisor << endl;
            //         break;
            //     }
            // }
            // // 15704845955, wrong - very slightly too high, by 45
            // // Found edge case: for 1-16, single digits do not count
        }
    }
    cout << total_sum << endl;

    return 0;
}
