// Day 06

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

using namespace std;

// Part One
// Could probably be simplified by storing all inputs without processing first,
// then processing in reverse order so that operator is considered first
int main() {
    string input {};
    string input_word {};
    bool is_first_row = true;
    vector<vector<int>> operand_list;
    long grand_total = 0;
    while (getline(cin, input)) {
        istringstream iss(input);   // istringstream for read only
        int problem_count = 0;
        if (input[0] != '+' && input[0] != '*') {
            while (iss >> input_word) {
                if (is_first_row) {
                    operand_list.push_back(vector<int> {stoi(input_word)});
                } else {
                    operand_list[problem_count].push_back(stoi(input_word));
                    problem_count++;
                }
            }
            is_first_row = false;
        } else {
            while (iss >> input_word) {
                long total {};
                if (input_word == "+") {
                    total = 0;
                    for (const int& x : operand_list[problem_count]) {
                        total += x;
                    }
                } else {
                    total = 1;
                    for (const int& x : operand_list[problem_count]) {
                        total *= x;
                    }
                }
                grand_total += total;
                problem_count++;
            }
        }
    }
    // for (const auto& row : operand_list) {
    //     for (const auto& col : row) {
    //         cout << col << ' ';
    //     }
    //     cout << '\n';
    // }

    cout << grand_total << endl;

    return 0;
}
