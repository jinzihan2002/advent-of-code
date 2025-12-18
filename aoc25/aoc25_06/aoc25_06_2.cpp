// Day 06

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

using namespace std;

// Part Two
int main() {
    string line {};
    vector<string> initial_input {};
    while (getline(cin, line)) {
        initial_input.push_back(line + ' ');    // add one whitespace for consistency
    }
    int num_number_rows = initial_input.size() - 1;
    
    // Process last row of operators first
    // Store operators with the correct amount of whitespace
    // Number of whitespace indicates number of operands
    vector<string> operator_list {};
    for (char c : initial_input[num_number_rows]) {
        if (c != ' ') {
            operator_list.push_back(string {c});
        } else {
            operator_list.back() += c;
        }
    }

    long grand_total = 0;
    int num_operators = operator_list.size();
    // Iterate over each set of operands and operator
    for (int i = num_operators - 1; i >= 0; --i) {
        char op_symbol = operator_list[i][0];
        // Number of columns of numbers is length of operator with whitespace, 
        // minus delimiting whitespace
        int num_operands = operator_list[i].size() - 1;
        long curr_total = (op_symbol == '+') ? 0 : 1;
        for (int j = 0; j < num_operands + 1; ++j) {
            string curr_num_str {};
            // Process each operand digit from top row to bottom row
            for (int k = 0; k < num_number_rows; ++k) {
                if (initial_input[k].back() != ' ') {
                    curr_num_str += initial_input[k].back();
                }
                // Remove processed operand digit
                initial_input[k].pop_back();
            }
            // Add or multiply operand to current total
            if (!curr_num_str.empty()) {
                if (op_symbol == '+') {
                    curr_total += stoi(curr_num_str);
                } else {
                    curr_total *= stoi(curr_num_str);
                }
            }
            // cout << curr_num_str << '\n';
        }
        grand_total += curr_total;
        // cout << curr_total << '\n';
    }

    cout << '\n' << grand_total << endl;

    return 0;
}
