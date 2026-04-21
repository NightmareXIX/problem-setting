#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    const int T_MIN = 1;
    const int T_MAX = 10000;
    const int N_MIN = 1;
    const int N_MAX = 200000;
    const int SUM_N_MAX = 200000;

    int t = inf.readInt(T_MIN, T_MAX, "t");
    inf.readEoln();

    long long sumN = 0;

    for (int tc = 1; tc <= t; tc++) {
        setTestCase(tc);

        int n = inf.readInt(N_MIN, N_MAX, "n");
        inf.readEoln();

        string s = inf.readToken();

        ensuref((int)s.size() == n,
                "test case %d: |s| = %d, but n = %d",
                tc, (int)s.size(), n);

        for (int i = 0; i < n; i++) {
            char c = s[i];
            ensuref((c >= 'a' && c <= 'z') || c == '?',
                    "test case %d: invalid character '%c' at position %d",
                    tc, c, i + 1);
        }

        sumN += n;
        ensuref(sumN <= SUM_N_MAX,
                "sum of n is %lld, exceeds limit %d",
                sumN, SUM_N_MAX);
        
        if (tc < t) {
            inf.readEoln();
        } else {
            if (!inf.seekEof()) {
                inf.readEoln();
            }
        }
    }

    inf.readEof();
    return 0;
}