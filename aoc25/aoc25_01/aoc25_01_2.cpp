// Day 01

#include <iostream>
#include <string>

using namespace std;

// Part Two
int main() {
    string line;
    int dial = 50;
    int count = 0;
    while (getline(cin, line)) {
        int distance = stoi(line.substr(1));
        count += distance / 100;    // every 100 rotations passes 0
        distance %= 100;    // only remainder changes dial position
        if (line[0] == 'L') {
            if (dial == 0) {    // edge case: if starting position is 0, it does not count
                dial = 100 - distance;
            } else if ((dial - distance) < 0) {     // passing 0 backwards counts
                count++;
                dial = 100 + dial - distance;
            } else {
                dial-= distance;
                if (dial == 0) {    // ending on 0 counts
                    count++;
                }
            }
        } else {
            dial += distance;
            if (dial > 99) {    // passing 0 forwards counts, straightforward
                count++;
                dial -= 100;
            }
        }
    };
    // cout << dial << ' ';
    cout << count << endl;

    return 0;
}
