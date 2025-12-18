// Day 08

#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>

#define CONNECTIONS 1000

using namespace std;

// Part One
// Store pairs of junctions by distance in min heap
// Use disjoint set union find to track junctions in same circuit
// Beware of overflow when calculating square!
struct PairDist {
    int a, b;
    long dist_sqr;
};

auto custom_greater = [](const PairDist& a, const PairDist& b) {
    return a.dist_sqr > b.dist_sqr;
};

// Disjoint set union find data structure
class UnionFind {
    vector<int> parent;
    vector<int> size;

public:
    // Constructor
    UnionFind(int n) {
        parent.resize(n);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
        size.resize(n, 1);
    }

    // Find root node of set with i, with path compression
    int find_root(int i) {
        int root = i;
        while (parent[root] != root) {
            root = parent[root];
        }
        while (parent[i] != i) {
            int temp = parent[i];
            parent[i] = root;
            i = temp;
        }
        return root;
    }

    // Union sets by size
    void union_sets(int x, int y) {
        int x_root = find_root(x);
        int y_root = find_root(y);
        if (x_root == y_root) {
            return;
        }
        if (size[x_root] > size[y_root]) {
            parent[y_root] = x_root;
            size[x_root] += size[y_root];
        } else {
            parent[x_root] = y_root;
            size[y_root] += size[x_root];
        }
    }

    // Get sizes of sets
    vector<int> get_sizes() {
        vector<int> sizes;
        for (int i = 0; i < parent.size(); ++i) {
            if (find_root(i) == i) {
                sizes.push_back(size[i]);
            }
        }
        return sizes;
    }

    // Get parents of nodes
    vector<int> get_parents() {
        return parent;
    }
};

int main() {
    string in_line {};
    vector<array<int, 3>> junctions {};
    // Process input to obtain triplets of coordinates
    while (getline(cin, in_line)) {
        istringstream iss(in_line);
        array<int, 3> junction {};
        string coord {};
        for (int i = 0; i < 3; ++i) {
            getline(iss, coord, ',');
            junction[i] = stoi(coord);
        }
        junctions.push_back(junction);
    }
    int num_junctions = junctions.size();

    // Calculate Euclidean distance squared between junctions, and store in min heap to track closest pairs
    priority_queue<PairDist, vector<PairDist>, decltype(custom_greater)> pair_pq(custom_greater);
    for (int i = 0; i < num_junctions - 1; ++i) {
        for (int j = i + 1; j < num_junctions; ++j) {
            // CAUTION! Use pow from cmath, or cast to long; simply multiplying twice causes overflow
            long dist_sqr = pow((junctions[i][0] - junctions[j][0]), 2) 
                    + pow((junctions[i][1] - junctions[j][1]), 2) 
                    + pow((junctions[i][2] - junctions[j][2]), 2);
            pair_pq.push(PairDist(i, j, dist_sqr));
        }
    }
    
    // Do union operations the required number of times to join circuits
    UnionFind junctions_uf(num_junctions);
    for (int i = 0; i < CONNECTIONS; ++i) {
        PairDist curr_pair = pair_pq.top();
        pair_pq.pop();
        junctions_uf.union_sets(curr_pair.a, curr_pair.b);
    }

    // Get circuit sizes and sort in descending order
    vector<int> circuit_sizes = junctions_uf.get_sizes();
    sort(circuit_sizes.rbegin(), circuit_sizes.rend());

    // vector<int> sets = junctions_uf.get_parents();
    // for (int i = 0; i < num_junctions; ++i) {
    //     cout << i << ' ' << sets[i] << '\n';
    // }

    // for (int size : circuit_sizes) {
    //     cout << size << '\n';
    // }

    // Get product of 3 largest circuits
    cout << circuit_sizes[0] * circuit_sizes[1] * circuit_sizes[2] << endl;

    return 0;
}
