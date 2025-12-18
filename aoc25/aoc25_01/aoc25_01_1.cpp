// Day 01

#include <iostream>
#include <string>

using namespace std;

// Part One
int main() {
    string line;
    int dial = 50;
    int count = 0;
    while (getline(cin, line)) {
        // cout << line[0] << ' ' << stoi(line.substr(1)) << endl;
        int distance = stoi(line.substr(1));
        if (line[0] == 'L') {
            dial -= distance;
            dial %= 100;
            if (dial < 0) {
                dial += 100;
            }
        } else {
            dial += distance;
            dial %= 100;
            if (dial > 99) {
                dial -= 100;
            }
        }
        if (dial == 0) {
            count++;
        }
    };
    // cout << dial << ' ';
    cout << count << endl;

    return 0;
}
