#include <bits/stdc++.h>
using namespace std;

static int countWatchtowers(const vector<int>& p) {
    int n = (int)p.size();
    int cnt = 0;
    for (int i = 1; i + 1 < n; i++) {
        if (p[i] > p[i - 1] && p[i] > p[i + 1]) {
            cnt++;
        }
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        cin >> n >> k;

        // This brute-force is intended only for stress/small tests.
        assert(n <= 9);

        vector<int> p(n);
        iota(p.begin(), p.end(), 1);

        int ans = 0;
        do {
            if (countWatchtowers(p) == k) {
                ans++;
            }
        } while (next_permutation(p.begin(), p.end()));

        cout << ans << '\n';
    }

    return 0;
}