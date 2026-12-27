// 2026 Day 02 Part 2

#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    // Hash table to track number of each waypoint 
    unordered_map<char, int> waypoints {};

    // Distance between waypoints = 6 - distance between indices
    char waypoint_seq[] = {'r', 'v', 'b', 'g', 'y', 'o'};
    
    string line;
    getline(cin, line);
    for (char c : line) {
        waypoints[c]++;
    }
    // for (const auto& pair : waypoints) {
    //     cout << pair.first << ' ' << pair.second << '\n';
    // }

    int dist_total = 0;
    // Starting from r, distance to next r is 6, and decrements for subsequent waypoints
    int dist_between = 6;

    for (int pos = 0; pos < 6; ++pos) {
        // While next furthest waypoint does not exist, decrement in-between distance
        if (waypoints.count(waypoint_seq[pos]) == 0) {
            dist_between--;
            continue;
        }
        // If next waypoint does exist, add distance from previous waypoint (using up 1 of the waypoint), 
        // and add 6 times remaining of the same waypoints
        dist_total += dist_between + (waypoints[waypoint_seq[pos]] - 1) * 6;
        dist_between = 5;
    }

    cout << dist_total << '\n';

    return 0;
}
