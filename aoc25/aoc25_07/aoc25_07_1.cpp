// Day 07

#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;

// Part One
int main() {
    string in_line {};
    int line_count = 0;
    vector<int> beam_positions {};
    int split_count = 0;
    while (getline(cin, in_line)) {
        line_count++;
        // Ignore even rows without splitters
        if (!(line_count % 2)) {
            continue;
        }
        // Get position of initial beam from first row
        if (line_count == 1) {
            beam_positions.push_back(in_line.find('S'));
            // cout << beam_positions.back() << '\n';
            continue;
        }
        // A new vector of positions is created for convenience, but this could be done in-place
        vector<int> new_beam_positions {};
        for (int pos : beam_positions) {
            // If there is a splitter at a beam position, 
            // add the preceding and succeeding positions to the new vector of positions
            if (in_line[pos] == '^') {
                split_count++;
                // Only for preceding position, check that it is not already in the vector
                if (new_beam_positions.empty() || new_beam_positions.back() != pos - 1) {
                    new_beam_positions.push_back(pos - 1);
                }
                new_beam_positions.push_back(pos + 1);
            }
            // If there is no splitter, add the current position to the new vector of positions,
            // checking that it is not already in the vector 
            else {
                if (new_beam_positions.empty() || new_beam_positions.back() != pos) {
                    new_beam_positions.push_back(pos);
                }
            }
        }
        beam_positions = new_beam_positions;
        // for (int i : beam_positions) {
        //     cout << i << ' ';
        // }
        // cout << '\n';
    }
    cout << split_count << endl;
    return 0;
}
