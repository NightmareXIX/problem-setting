#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    int t = inf.readInt();

    for (int tc = 1; tc <= t; tc++) {
        setTestCase(tc);

        int juryAns = ans.readInt(0, 998244352, "jury_answer");
        int partAns = ouf.readInt(0, 998244352, "participant_answer");

        if (juryAns != partAns) {
            quitf(_wa, "Wrong answer on test case %d: expected %d, found %d",
                  tc, juryAns, partAns);
        }
    }

    if (!ouf.seekEof()) {
        quitf(_pe, "Extra output found");
    }

    quitf(_ok, "All %d answers are correct", t);
}