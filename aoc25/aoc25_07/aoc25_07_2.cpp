// Day 07

#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;

// Part Two
// Hint from Reddit: do similar to Part One, but count how many times each position is passed 
// instead of simply subtracting double-counts, then summing the passed counts to get the answer
int main() {
    string in_line {};
    int line_count = 0;
    // Use vector containing pairs of position, and how many times position is passed
    vector<array<long, 2>> beam_positions {};
    while (getline(cin, in_line)) {
        line_count++;
        // Ignore even rows without splitters
        if (!(line_count % 2)) {
            continue;
        }
        // Get position of initial beam from first row; it is passed once
        if (line_count == 1) {
            beam_positions.push_back(array<long, 2> {long(in_line.find('S')), 1});
            continue;
        }
        
        vector<array<long, 2>> new_beam_positions {};
        for (auto& pos : beam_positions) {
            // If there is a splitter at a beam position, 
            // add the preceding and succeeding positions to the new vector of positions, 
            // and maintain correct count of times the positions are passed
            if (in_line[pos[0]] == '^') {
                // For preceding position, if not in vector, keep same count of times passed
                if (new_beam_positions.empty() || new_beam_positions.back()[0] != pos[0] - 1) {
                    new_beam_positions.push_back(array<long, 2> {pos[0] - 1, pos[1]});
                } else {    // if in vector, add to existing count of times passed
                    array<long, 2> back_pos = new_beam_positions.back();
                    new_beam_positions.back() = array<long, 2> {back_pos[0], back_pos[1] + pos[1]};
                }
                // For succeeding position, just keep same count of times passed
                new_beam_positions.push_back(array<long, 2> {pos[0] + 1, pos[1]});
            }
            // If there is no splitter, add the current position to the new vector of positions,
            // and maintain correct count of times passed, similar to preceding position
            else {
                if (new_beam_positions.empty() || new_beam_positions.back()[0] != pos[0]) {
                    new_beam_positions.push_back(array<long, 2> {pos[0], pos[1]});
                } else {
                    array<long, 2> back_pos = new_beam_positions.back();
                    new_beam_positions.back() = array<long, 2> {back_pos[0], back_pos[1] + pos[1]};
                }
            }
        }
        beam_positions = new_beam_positions;
        // for (auto& i : beam_positions) {
        //     cout << i[0] << ' ';
        // }
        // cout << '\n';
    }

    // The sum of count of times each position is passed at the end is the number of timelines
    long num_timelines = 0;
    for (const auto& pos : beam_positions) {
        num_timelines += pos[1];
    }
    cout << num_timelines << endl;
    
    return 0;
}

// // Part Two
// // Failed recursive approach - execution takes too long for very large input
// void check_paths(const vector<string>& lines, const int& line_count, 
//         int beam_position, int line_num, long long& num_timelines) {
//     if (line_num == line_count + 1) {
//         num_timelines++;
//         return;
//     }
//     if (lines[line_num-1][beam_position] != '^') {
//         check_paths(lines, line_count, beam_position, line_num + 1, num_timelines);
//     } else {
//         check_paths(lines, line_count, beam_position - 1, line_num + 1, num_timelines);
//         check_paths(lines, line_count, beam_position + 1, line_num + 1, num_timelines);
//     }
//     return;
// }

// int main() {
//     string in_line {};
//     int line_count = 0;
//     vector<string> lines {};
//     int beam_position {};
//     while (getline(cin, in_line)) {
//         line_count++;
//         if (!(line_count % 2)) {
//             continue;
//         }
//         if (line_count == 1) {
//             beam_position = in_line.find('S');
//             continue;
//         }
//         lines.push_back(in_line);
//     }
//     line_count = lines.size();
    
//     long long num_timelines = 0;
//     int line_num = 1;
//     check_paths(lines, line_count, beam_position, line_num, num_timelines);

//     cout << num_timelines << endl;

//     return 0;
// }
