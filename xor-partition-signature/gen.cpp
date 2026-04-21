#ifdef _MSC_VER
#pragma warning(disable:4459)
#endif

#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

static int n, m, FULL;

int getIntArg(int argc, char* argv[], int idx, int def = -1) {
    return (idx < argc ? atoi(argv[idx]) : def);
}

string getStrArg(int argc, char* argv[], int idx, const string& def = "") {
    return (idx < argc ? string(argv[idx]) : def);
}

int randomMaskByDensity(const vector<int>& bits, int density) {
    int mask = 0;
    for (int b : bits) {
        if (rnd.next(1, 100) <= density) {
            mask |= (1 << b);
        }
    }
    return mask;
}

vector<int> randomPermutation(int len) {
    vector<int> p(len);
    iota(p.begin(), p.end(), 0);
    for (int i = 0; i < len; i++) {
        int j = rnd.next(i, len - 1);
        swap(p[i], p[j]);
    }
    return p;
}

int rotateMaskLeft(int x, int shift) {
    if (m == 0) return x;
    shift %= m;
    if (shift < 0) shift += m;
    return ((x << shift) | (x >> (m - shift))) & FULL;
}

void printTest(const vector<int>& a) {
    println(n, m);
    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    n = getIntArg(argc, argv, 1);
    m = getIntArg(argc, argv, 2);
    string mode = getStrArg(argc, argv, 3, "random");
    int param = getIntArg(argc, argv, 4, -1);

    ensuref(1 <= n && n <= 50000, "n must be in [1, 50000]");
    ensuref(1 <= m && m <= 10, "m must be in [1, 10]");

    FULL = (1 << m) - 1;
    vector<int> a(n, 0);
    vector<int> allBits(m);
    iota(allBits.begin(), allBits.end(), 0);

    if (mode == "all_zero") {
        fill(a.begin(), a.end(), 0);
    }
    else if (mode == "all_full") {
        fill(a.begin(), a.end(), FULL);
    }
    else if (mode == "random") {
        int density = (param == -1 ? 50 : param);
        ensuref(0 <= density && density <= 100, "density must be in [0, 100]");
        for (int i = 0; i < n; i++) a[i] = randomMaskByDensity(allBits, density);
    }
    else if (mode == "sparse") {
        int density = (param == -1 ? 10 : param);
        ensuref(0 <= density && density <= 100, "density must be in [0, 100]");
        for (int i = 0; i < n; i++) a[i] = randomMaskByDensity(allBits, density);
    }
    else if (mode == "dense") {
        int density = (param == -1 ? 90 : param);
        ensuref(0 <= density && density <= 100, "density must be in [0, 100]");
        for (int i = 0; i < n; i++) a[i] = randomMaskByDensity(allBits, density);
    }
    else if (mode == "impossible") {
        int availBits = (param == -1 ? max(0, m - 1) : param);
        ensuref(0 <= availBits && availBits < m, "availBits must be in [0, m-1]");

        vector<int> perm = randomPermutation(m);
        vector<int> goodBits;
        for (int i = 0; i < availBits; i++) goodBits.push_back(perm[i]);

        for (int i = 0; i < n; i++) a[i] = randomMaskByDensity(goodBits, 50);

        for (int i = 0; i < min(n, availBits); i++) {
            a[i] |= (1 << goodBits[i]);
        }
    }
    else if (mode == "answer_one") {
        int density = (param == -1 ? 50 : param);
        ensuref(0 <= density && density <= 100, "density must be in [0, 100]");

        int xr = 0;
        for (int i = 0; i + 1 < n; i++) {
            a[i] = randomMaskByDensity(allBits, density);
            xr ^= a[i];
        }
        a[n - 1] = xr ^ FULL;
    }
    else if (mode == "single_bits") {
        vector<int> perm = randomPermutation(m);
        for (int i = 0; i < n; i++) {
            int b = perm[i % m];
            a[i] = (1 << b);
        }
    }
    else if (mode == "alternating") {
        int A = rnd.next(0, FULL);
        int B = rnd.next(0, FULL);
        while (B == A) B = rnd.next(0, FULL);
        for (int i = 0; i < n; i++) a[i] = (i & 1 ? B : A);
    }
    else if (mode == "complement") {
        int A = rnd.next(0, FULL);
        int B = FULL ^ A;
        for (int i = 0; i < n; i++) a[i] = (i & 1 ? B : A);
    }
    else if (mode == "blocks") {
        int blockLen = (param == -1 ? max(1, m) : param);
        ensuref(blockLen >= 1, "blockLen must be >= 1");

        vector<int> pool;
        pool.push_back(0);
        pool.push_back(FULL);
        for (int b = 0; b < m; b++) pool.push_back(1 << b);
        for (int rep = 0; rep < max(3, m); rep++) pool.push_back(rnd.next(0, FULL));

        for (int i = 0; i < n; ) {
            int val = pool[rnd.next(0, (int)pool.size() - 1)];
            int len = rnd.next(1, blockLen);
            for (int j = 0; j < len && i < n; j++, i++) a[i] = val;
        }
    }
    else if (mode == "stair") {
        for (int i = 0; i < n; i++) {
            int k = (i % m) + 1;
            int base = (1 << k) - 1;
            int shift = (i / max(1, m)) % m;
            a[i] = rotateMaskLeft(base, shift);
        }
    }
    else if (mode == "one_hot_noise") {
        int noise = (param == -1 ? 15 : param);
        ensuref(0 <= noise && noise <= 100, "noise must be in [0, 100]");
        vector<int> perm = randomPermutation(m);
        for (int i = 0; i < n; i++) {
            if (rnd.next(1, 100) <= noise) a[i] = rnd.next(0, FULL);
            else a[i] = 1 << perm[i % m];
        }
    }
    else {
        ensuref(false, "Unknown mode: %s", mode.c_str());
    }

    for (int x : a) {
        ensuref(0 <= x && x <= FULL, "generated value out of range");
    }

    printTest(a);
    return 0;
}