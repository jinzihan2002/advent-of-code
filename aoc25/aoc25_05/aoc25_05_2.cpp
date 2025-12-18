// Day 05

#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

// Part Two
// Similar to 2023 CS1010 APC
bool can_merge(const pair<long, long>& a, const pair<long, long>& b) {
    if ((a.first > b.second + 1) || (b.first > a.second + 1)) {
        return false;
    }
    return true;
}

pair<long, long> merge_ranges(const pair<long, long>& a, const pair<long, long>& b) {
    pair<long, long> merged_range {};
    merged_range.first = (a.first < b.first) ? a.first : b.first;
    merged_range.second = (a.second > b.second) ? a.second : b.second;
    return merged_range;
}

int main() {
    // Store non-overlapping ranges in ascending order vector
    vector<pair<long, long>> ranges {};
    string input {};
    while (getline(cin, input)) {
        // Stop after first half of input
        if (input == "") {
            break;
        }

        int pos = input.find('-');
        long start = stol(input.substr(0, pos));
        long end = stol(input.substr(pos + 1));
        pair<long, long> new_range {start, end};

        // Insert first range directly, no checks required
        if (ranges.empty()) {
            ranges.push_back(new_range);
            continue;
        }

        int ranges_size = ranges.size();
        // Check new input range against all existing ranges
        for (int i = 0; i < ranges_size; ++i) {
            // If can be merged with an existing range, keep merging with successive ranges if possible
            if (can_merge(new_range, ranges[i])) {
                new_range = merge_ranges(new_range, ranges[i]);
                int j = i + 1;
                for (; can_merge(new_range, ranges[j]) && j < ranges_size; ++j) {
                    new_range = merge_ranges(new_range, ranges[j]);
                }
                // Delete ranges that have been merged and insert single new merged range at correct position
                ranges.erase(ranges.begin() + i, ranges.begin() + j);
                ranges.insert(ranges.begin() + i, new_range);
                break;
            }
            // If cannot be merged, insert new range at position that maintains ascending order 
            else {
                if (new_range.second < ranges[i].first) {
                    ranges.insert(ranges.begin() + i, new_range);
                    break;
                }
                // If new range is larger than last existing range, push to back
                if (i == ranges_size - 1) {
                    ranges.push_back(new_range);
                }
            }
        }
    }

    long id_count = 0;
    for (const auto& range : ranges) {
        id_count += range.second - range.first + 1;
        // cout << range.first << '-' << range.second << '\n';
    }
    cout << id_count << endl;

    return 0;
}
