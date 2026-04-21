#include "testlib.h"
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <numeric>

using namespace std;

int main(int argc, char* argv[]) {
    // Initialize the generator with testlib
    registerGen(argc, argv, 1);

    // Command line arguments:
    // argv[1]: t (number of test cases)
    // argv[2]: sum_n (total N across all test cases)
    // argv[3]: sum_m (total M across all test cases)
    // argv[4]: max_k (maximum number of jesters per test case)
    // argv[5]: max_cost (maximum value for J_i and G_i)
    // argv[6]: type (graph topology: "random", "connected", "path", "star", "disconnected")
    
    int t = atoi(argv[1]);
    int sum_n = atoi(argv[2]);
    int sum_m = atoi(argv[3]);
    int max_k = atoi(argv[4]);
    long long max_cost = atoll(argv[5]);
    string type = argv[6];

    // Partition sum_n among t test cases (each N >= 2)
    vector<int> Ns(t, 2);
    int rem_n = sum_n - 2 * t;
    for (int i = 0; i < rem_n; i++) {
        Ns[rnd.next(t)]++;
    }

    // FIXED LOGIC: Allocate minimum required edges first to prevent validator desync!
    vector<int> Ms(t, 0);
    int rem_m = sum_m;
    for (int i = 0; i < t; i++) {
        int min_edges = 0;
        // Connected graphs require at least N-1 edges
        if (type == "connected" || type == "path" || type == "star") {
            min_edges = Ns[i] - 1;
        }
        Ms[i] = min_edges;
        rem_m -= min_edges;
    }

    // Distribute the remaining M edges randomly
    if (rem_m > 0) {
        for (int i = 0; i < rem_m; i++) {
            Ms[rnd.next(t)]++;
        }
    }

    cout << t << "\n";

    for (int tc = 0; tc < t; tc++) {
        int n = Ns[tc];
        long long max_possible_edges = 1LL * n * (n - 1) / 2;
        int m = (int)min((long long)Ms[tc], max_possible_edges);
        
        int k = rnd.next(0, max_k);

        cout << n << " " << m << " " << k << "\n";

        // Generate costs for J_i and G_i
        for (int i = 1; i <= n; i++) {
            long long j_cost = rnd.next(0LL, max_cost);
            long long g_cost = rnd.next(0LL, max_cost);
            
            if (rnd.next(1, 10) <= 2) { 
                if (rnd.next(0, 1)) j_cost = rnd.next(0LL, 10LL);
                else g_cost = rnd.next(0LL, 10LL);
            }

            cout << j_cost << " " << g_cost << "\n";
        }

        vector<pair<int, int>> edges;
        set<pair<int, int>> existing_edges;

        auto add_edge = [&](int u, int v) {
            if (u > v) swap(u, v);
            if (u != v && existing_edges.find({u, v}) == existing_edges.end()) {
                existing_edges.insert({u, v});
                if (rnd.next(0, 1)) edges.push_back({u, v});
                else edges.push_back({v, u});
            }
        };

        if (type == "connected" || type == "path" || type == "star") {
            vector<int> p(n);
            iota(p.begin(), p.end(), 1);
            shuffle(p.begin(), p.end());

            swap(p[0], *find(p.begin(), p.end(), 1));
            swap(p[n - 1], *find(p.begin(), p.end(), n));

            if (type == "path") {
                for (int i = 0; i < n - 1; i++) {
                    add_edge(p[i], p[i + 1]);
                }
            } else if (type == "star") {
                for (int i = 1; i < n; i++) {
                    add_edge(p[0], p[i]);
                }
            } else { // "connected"
                for (int i = 1; i < n; i++) {
                    add_edge(p[i], p[rnd.next(0, i - 1)]);
                }
            }
        } 

        while (edges.size() < (size_t)m) { 
            int u = rnd.next(1, n);
            int v = rnd.next(1, n);
            add_edge(u, v);
        }

        shuffle(edges.begin(), edges.end());

        for (auto edge : edges) {
            cout << edge.first << " " << edge.second << "\n";
        }
    }

    return 0;
}