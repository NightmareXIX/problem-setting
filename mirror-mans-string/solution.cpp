#include <bits/stdc++.h>
using namespace std;

char opp(char c) {
    return char('a' + 'z' - c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        if (n % 2 == 1) {
            cout << -1 << '\n';
            continue;
        }

        bool ok = true;

        for (int i = 0; i < n / 2; i++) {
            int j = n - 1 - i;

            if (s[i] == '?' && s[j] == '?') {
                s[i] = 'a';
                s[j] = 'z';
            } else if (s[i] == '?') {
                s[i] = opp(s[j]);
            } else if (s[j] == '?') {
                s[j] = opp(s[i]);
            } else {
                if (opp(s[i]) != s[j]) {
                    ok = false;
                    break;
                }
            }
        }

        cout << (ok ? s : "-1") << '\n';
    }

    return 0;
}