// 2026 Day 02 Part 1

#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    // Map waypoints to integer positions
    unordered_map<char, int> waypoint_map {
        {'r', 0}, 
        {'o', 1}, 
        {'y', 2}, 
        {'g', 3}, 
        {'b', 4}, 
        {'v', 5}
    };
    int curr_pos = 0;
    int dist_total = 0;
    string line;
    getline(cin, line);

    for (char c : line) {
        // cout << waypoint_map[c] << '\n';
        int dist = waypoint_map[c] - curr_pos;
        // If negative, waypoint has wrapped around to next roygbv pattern, 
        // so add 6 for actual distance
        if (dist <= 0) {
            dist += 6;
        }
        dist_total += dist;
        curr_pos = waypoint_map[c];
    }

    cout << dist_total << '\n';

    return 0;
}
