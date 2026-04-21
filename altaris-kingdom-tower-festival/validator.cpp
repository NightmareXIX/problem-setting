#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    const int MAX_T = 10000;
    const int MAX_SUM_N = 5000;

    int t = inf.readInt(1, MAX_T, "t");
    inf.readEoln();

    long long sumN = 0;

    for (int tc = 1; tc <= t; tc++) {
        setTestCase(tc);

        int n = inf.readInt(1, 5000, "n");
        inf.readSpace();
        int k = inf.readInt(0, n, "k");

        sumN += n;
        ensuref(sumN <= MAX_SUM_N,
                "Sum of n over all test cases must not exceed %d, but got %lld",
                MAX_SUM_N, sumN);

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