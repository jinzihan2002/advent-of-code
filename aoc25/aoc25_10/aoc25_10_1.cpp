// Day 10

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

// Part One
// BFS on graph with light combination states as vertices
// Convert light and button patterns to binary sequences to easily XOR
int main() {
    int total_presses = 0;

    // Process input one line at a time
    string in_line {};
    while (getline(cin, in_line)) {
        istringstream iss(in_line);
        string in_section;
        vector<string> in_sections {};
        while (getline(iss, in_section, ' ')) {
            in_sections.push_back(in_section);
        }

        // Process indicator light diagram (first element in []), store as binary sequence
        string target_str = in_sections[0];
        int num_lights = 0;
        int target_lights = 0;
        for (char c : target_str) {
            if (c == '.' || c == '#') {
                num_lights++;
                target_lights <<= 1;
                if (c == '#') {
                    target_lights |= 1;
                }
            }
        }
        // cout << target_lights << ' ' << num_lights << '\n';

        // Process button wiring schematic combinations, store each as binary sequence
        vector<int> buttons_combs {};
        for (int i = 1; i < in_sections.size() - 1; ++i) {
            istringstream iss2(in_sections[i].substr(1, in_sections[i].size() - 2));
            vector<int> indices(num_lights, 0);
            string index_str;
            while (getline(iss2, index_str, ',')) {
                indices[stoi(index_str)] = 1;
                // cout << index_str << ' ';
            }
            int button = 0;
            for (int index : indices) {
                if (index) {
                    button |= 1;
                }
                button <<= 1;
            }
            button >>= 1;
            buttons_combs.push_back(button);
        }
        
        // Do BFS on graph where vertices represent light combination states
        unordered_set<int> existing_combs {};
        queue<array<int, 2>> lights_combs {};
        // Enqueue light combination states, and fewest button presses to reach state
        lights_combs.push(array<int, 2>{0, 0});
        while (!lights_combs.empty()) {
            array<int, 2> curr_comb = lights_combs.front();
            lights_combs.pop();
            
            // Get fewest presses once target combination reached, and add to total
            if (curr_comb[0] == target_lights) {
                // cout << curr_comb[1] << '\n';
                total_presses += curr_comb[1];
                break;
            }

            for (int button_comb : buttons_combs) {
                // XOR light and button patterns to toggle and obtain new light combination
                int new_comb = curr_comb[0] ^ button_comb;
                // If combination hasn't been reached yet, enqueue new state with +1 presses
                if (!existing_combs.contains(new_comb)) {
                    existing_combs.insert(new_comb);
                    lights_combs.push(array<int, 2>{new_comb, curr_comb[1] + 1});
                }
            }
        }
    }

    cout << total_presses << endl;

    return 0;
}
