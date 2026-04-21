#include <bits/stdc++.h>
using namespace std;

char opp(char c) {
    return char('a' + 'z' - c);
}

bool found;
string bestAns;
string s, cur;
int n;

void dfs(int i) {
    if (found) return; // first found is lexicographically smallest
    if (i == n / 2) {
        found = true;
        bestAns = cur;
        return;
    }

    int j = n - 1 - i;

    if (s[i] != '?' && s[j] != '?') {
        if (opp(s[i]) != s[j]) return;
        cur[i] = s[i];
        cur[j] = s[j];
        dfs(i + 1);
        return;
    }

    if (s[i] == '?' && s[j] == '?') {
        for (char c = 'a'; c <= 'z'; c++) {
            cur[i] = c;
            cur[j] = opp(c);
            dfs(i + 1);
            if (found) return;
        }
        return;
    }

    if (s[i] == '?') {
        cur[j] = s[j];
        cur[i] = opp(s[j]);
        dfs(i + 1);
        return;
    }

    cur[i] = s[i];
    cur[j] = opp(s[i]);
    dfs(i + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        cin >> n >> s;

        if (n % 2 == 1) {
            cout << -1 << '\n';
            continue;
        }

        cur = s;
        found = false;
        bestAns.clear();

        dfs(0);

        if (found) cout << bestAns << '\n';
        else cout << -1 << '\n';
    }

    return 0;
}