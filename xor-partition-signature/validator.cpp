#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    const int MAXN = 50000;
    const int MAXM = 10;

    int n = inf.readInt(1, MAXN, "n");
    inf.readSpace();
    int m = inf.readInt(1, MAXM, "m");
    inf.readEoln();

    int maxA = (1 << m) - 1;
    for (int i = 0; i < n; i++) {
        inf.readInt(0, maxA, format("a[%d]", i + 1).c_str());
        if (i + 1 < n) inf.readSpace();
        else inf.readEoln();
    }

    inf.readEof();
    return 0;
}