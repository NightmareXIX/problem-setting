#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int N, M, K;
        cin >> N >> M >> K;

        vector<ll> J(N + 1), G(N + 1);
        for (int i = 1; i <= N; i++) {
            cin >> J[i] >> G[i];
        }

        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        auto cost = [&](int city, int mood) -> ll {
            return (mood == 0 ? J[city] : G[city]);
        };

        // id(city, used, mood)
        auto id = [&](int city, int used, int mood) -> int {
            return ((city * (K + 1) + used) << 1) | mood;
        };

        int totalStates = (N + 1) * (K + 1) * 2;
        vector<ll> dist(totalStates, INF);

        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

        // Start at city 1, 0 jesters used, Joyful (0), and no cost paid at city 1
        int start = id(1, 0, 0);
        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [d, state] = pq.top();
            pq.pop();

            if (d != dist[state]) continue;

            int mood = state & 1;
            int tmp = state >> 1;
            int used = tmp % (K + 1);
            int u = tmp / (K + 1);

            for (int v : adj[u]) {
                // 1) Move without jester -> mood flips
                int newMood = mood ^ 1;
                int nxt = id(v, used, newMood);
                ll nd = d + cost(v, newMood);
                if (nd < dist[nxt]) {
                    dist[nxt] = nd;
                    pq.push({nd, nxt});
                }

                // 2) Move with jester -> mood stays same
                if (used < K) {
                    newMood = mood;
                    nxt = id(v, used + 1, newMood);
                    nd = d + cost(v, newMood);
                    if (nd < dist[nxt]) {
                        dist[nxt] = nd;
                        pq.push({nd, nxt});
                    }
                }
            }
        }

        ll ans = INF;
        for (int used = 0; used <= K; used++) {
            for (int mood = 0; mood < 2; mood++) {
                ans = min(ans, dist[id(N, used, mood)]);
            }
        }

        if (ans == INF) cout << -1 << '\n';
        else cout << ans << '\n';
    }

    return 0;
}