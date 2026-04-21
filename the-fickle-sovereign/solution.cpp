#include <iostream>
#include <vector>
#include <queue>
#include <array>

using namespace std;

const long long INF = 1e18; 

struct State {
    long long cost;
    int u;
    int m; 
    int k; 
    
    bool operator>(const State& other) const {
        return cost > other.cost;
    }
};

void solve() {
    int n, m_edges, k_max;
    cin >> n >> m_edges >> k_max;
    
    vector<long long> J(n + 1), G(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> J[i] >> G[i];
    }
    
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m_edges; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    // OPTIMIZATION: Use a 1D vector of 2D arrays. 
    // This is vastly faster and avoids massive heap allocation overhead.
    // Dimensions: dist[node][mood][jesters_left]
    vector<array<array<long long, 11>, 2>> dist(n + 1);
    
    // Initialize with INF
    for (int i = 1; i <= n; i++) {
        for (int m = 0; m < 2; m++) {
            for (int k = 0; k <= k_max; k++) {
                dist[i][m][k] = INF;
            }
        }
    }
    
    priority_queue<State, vector<State>, greater<State>> pq;
    
    dist[1][0][k_max] = 0;
    pq.push({0, 1, 0, k_max});
    
    long long ans = INF;
    
    while (!pq.empty()) {
        State curr = pq.top();
        pq.pop();
        
        if (curr.cost > dist[curr.u][curr.m][curr.k]) continue;
        
        if (curr.u == n) {
            ans = curr.cost;
            break; 
        }
        
        for (int v : adj[curr.u]) {
            // --- Option 1: Do NOT use a Jester ---
            int next_m = 1 - curr.m; 
            long long weight = (next_m == 0) ? J[v] : G[v];
            
            if (curr.cost + weight < dist[v][next_m][curr.k]) {
                dist[v][next_m][curr.k] = curr.cost + weight;
                pq.push({dist[v][next_m][curr.k], v, next_m, curr.k});
            }
            
            // --- Option 2: USE a Jester (if we have any left) ---
            if (curr.k > 0) {
                int next_m_jester = curr.m; 
                long long weight_jester = (next_m_jester == 0) ? J[v] : G[v];
                
                if (curr.cost + weight_jester < dist[v][next_m_jester][curr.k - 1]) {
                    dist[v][next_m_jester][curr.k - 1] = curr.cost + weight_jester;
                    pq.push({dist[v][next_m_jester][curr.k - 1], v, next_m_jester, curr.k - 1});
                }
            }
        }
    }
    
    if (ans == INF) {
        cout << -1 << "\n";
    } else {
        cout << ans << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}