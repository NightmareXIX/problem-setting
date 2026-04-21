#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    vector<pair<int, int>> queries(t);
    int maxN = 0;

    for (int i = 0; i < t; i++) {
        int n, k;
        cin >> n >> k;
        queries[i] = {n, k};
        maxN = max(maxN, n);
    }

    vector<vector<int>> dp(maxN + 1);

    dp[1] = vector<int>(1, 1); // dp[1][0] = 1

    for (int n = 2; n <= maxN; n++) {
        int maxK = (n - 1) / 2;
        int prevMaxK = (n - 2) / 2;

        dp[n].assign(maxK + 1, 0);

        for (int k = 0; k <= maxK; k++) {
            long long ways = 0;

            // Insert n into a permutation of size n-1
            // without changing the number of peaks
            if (k <= prevMaxK) {
                ways += 1LL * (2 * k + 2) * dp[n - 1][k];
            }

            // Insert n into a permutation of size n-1
            // and increase the number of peaks by 1
            if (k - 1 >= 0 && k - 1 <= prevMaxK) {
                ways += 1LL * (n - 2 * k) * dp[n - 1][k - 1];
            }

            dp[n][k] = (int)(ways % MOD);
        }
    }

    for (auto [n, k] : queries) {
        int maxK = (n - 1) / 2;
        if (k < 0 || k > maxK) {
            cout << 0 << '\n';
        } else {
            cout << dp[n][k] << '\n';
        }
    }

    return 0;
}