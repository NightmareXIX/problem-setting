#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

static int maxPeaks(int n) {
    return (n - 1) / 2;
}

static vector<int> uniqueVec(vector<int> v) {
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    return v;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    if (argc < 4) {
        quitf(_fail, "Usage: %s <maxSumN> <maxT> <mode>", argv[0]);
    }

    int maxSumN = atoi(argv[1]);
    int maxT = atoi(argv[2]);
    string mode = argv[3];

    if (maxSumN <= 0) quitf(_fail, "maxSumN must be positive");
    if (maxT <= 0) quitf(_fail, "maxT must be positive");

    vector<pair<int, int>> tests;
    int remaining = maxSumN;

    auto add_test = [&](int n, int k) -> bool {
        if (n < 1) return false;
        if (k < 0) return false;
        if (k > n) return false;
        if ((int)tests.size() >= maxT) return false;
        if (remaining < n) return false;
        tests.push_back({n, k});
        remaining -= n;
        return true;
    };

    auto random_n_small = [&](int lim) -> int {
        return rnd.next(1, max(1, min(12, lim)));
    };

    auto random_n_any = [&](int lim) -> int {
        if (lim == 1) return 1;
        if (rnd.next(0, 4) == 0) return lim;
        return rnd.next(1, lim);
    };

    auto random_k_any = [&](int n) -> int {
        return rnd.next(0, n);
    };

    auto random_k_impossible = [&](int n) -> int {
        int mp = maxPeaks(n);
        if (mp == n) return n;
        return rnd.next(mp + 1, n);
    };

    auto boundary_values = [&](int n) -> vector<int> {
        int mp = maxPeaks(n);
        vector<int> v = {
            0,
            mp,
            min(n, mp + 1),
            n
        };
        return uniqueVec(v);
    };

    auto near_boundary_values = [&](int n) -> vector<int> {
        int mp = maxPeaks(n);
        vector<int> v = {
            0,
            max(0, mp - 2),
            max(0, mp - 1),
            mp,
            min(n, mp + 1),
            min(n, mp + 2),
            n
        };
        return uniqueVec(v);
    };

    auto pick_random_from = [&](const vector<int>& v) -> int {
        return v[rnd.next(0, (int)v.size() - 1)];
    };

    if (mode == "small") {
        int tLimit = rnd.next(1, min(maxT, maxSumN));
        for (int i = 0; i < tLimit && remaining > 0; i++) {
            int n = random_n_small(remaining);
            int k = random_k_any(n);
            add_test(n, k);
        }
    }
    else if (mode == "random") {
        int tLimit = rnd.next(1, min(maxT, maxSumN));
        for (int i = 0; i < tLimit && remaining > 0; i++) {
            int n = random_n_any(remaining);
            int k = random_k_any(n);
            add_test(n, k);
            if (remaining > 0 && rnd.next(0, 5) == 0) break;
        }
    }
    else if (mode == "impossible") {
        int tLimit = rnd.next(1, min(maxT, maxSumN));
        for (int i = 0; i < tLimit && remaining > 0; i++) {
            int n = random_n_any(remaining);
            int k = random_k_impossible(n);
            add_test(n, k);
            if (remaining > 0 && rnd.next(0, 5) == 0) break;
        }
    }
    else if (mode == "boundary") {
        int tLimit = rnd.next(1, min(maxT, maxSumN));
        for (int i = 0; i < tLimit && remaining > 0; i++) {
            int n = random_n_any(remaining);
            int k = pick_random_from(boundary_values(n));
            add_test(n, k);
            if (remaining > 0 && rnd.next(0, 4) == 0) break;
        }
    }
    else if (mode == "mixed") {
        int tLimit = rnd.next(1, min(maxT, maxSumN));
        for (int i = 0; i < tLimit && remaining > 0; i++) {
            int pick = rnd.next(0, 5);
            int n, k;

            if (pick == 0) {
                n = random_n_small(remaining);
                k = random_k_any(n);
            } else if (pick == 1) {
                n = random_n_any(remaining);
                k = random_k_any(n);
            } else if (pick == 2) {
                n = random_n_any(remaining);
                k = random_k_impossible(n);
            } else if (pick == 3) {
                n = random_n_any(remaining);
                k = pick_random_from(boundary_values(n));
            } else if (pick == 4) {
                n = random_n_any(remaining);
                k = pick_random_from(near_boundary_values(n));
            } else {
                n = random_n_small(remaining);
                k = pick_random_from(near_boundary_values(n));
            }

            add_test(n, k);

            if (remaining > 0 && rnd.next(0, 6) == 0) break;
        }
    }
    else if (mode == "tiny_exhaustive") {
        for (int n = 1; ; n++) {
            int needTests = n + 1;
            int needSum = n * (n + 1);
            if ((int)tests.size() + needTests > maxT) break;
            if (remaining < needSum) break;

            for (int k = 0; k <= n; k++) {
                add_test(n, k);
            }
        }
    }
    else if (mode == "many_small") {
        vector<int> pattern = {1, 1, 1, 2, 2, 3, 4, 5};
        int ptr = 0;

        while (remaining > 0 && (int)tests.size() < maxT) {
            int n = pattern[ptr % (int)pattern.size()];
            ptr++;

            if (n > remaining) n = remaining;

            vector<int> cand = near_boundary_values(n);
            int k = cand[(ptr - 1) % (int)cand.size()];

            if (!add_test(n, k)) break;
        }
    }
    else if (mode == "near_boundary") {
        int tLimit = rnd.next(1, min(maxT, maxSumN));
        for (int i = 0; i < tLimit && remaining > 0; i++) {
            int n = random_n_any(remaining);
            int k = pick_random_from(near_boundary_values(n));
            add_test(n, k);
            if (remaining > 0 && rnd.next(0, 4) == 0) break;
        }
    }
    else if (mode == "maxstress") {
        int parts = min(maxT, min(5, maxSumN));
        vector<int> sizes(parts, maxSumN / parts);
        for (int i = 0; i < maxSumN % parts; i++) sizes[i]++;

        vector<int> profile = {0, 1, 2, 3, 4};
        // 0 -> k=0
        // 1 -> k=maxPeaks(n)
        // 2 -> k=maxPeaks(n)-1
        // 3 -> k=maxPeaks(n)+1
        // 4 -> k=n

        for (int i = 0; i < parts; i++) {
            int n = sizes[i];
            int mp = maxPeaks(n);
            int type = profile[i % (int)profile.size()];
            int k = 0;

            if (type == 0) k = 0;
            else if (type == 1) k = mp;
            else if (type == 2) k = max(0, mp - 1);
            else if (type == 3) k = min(n, mp + 1);
            else k = n;

            add_test(n, k);
        }
    }
    else if (mode == "max_zero") {
        add_test(maxSumN, 0);
    }
    else if (mode == "max_peak") {
        add_test(maxSumN, maxPeaks(maxSumN));
    }
    else if (mode == "max_near") {
        add_test(maxSumN, max(0, maxPeaks(maxSumN) - 1));
    }
    else if (mode == "max_impossible") {
        add_test(maxSumN, min(maxSumN, maxPeaks(maxSumN) + 1));
    }
    else if (mode == "max_full") {
        add_test(maxSumN, maxSumN);
    }
    else {
        quitf(_fail, "Unknown mode: %s", mode.c_str());
    }

    if (tests.empty()) {
        add_test(1, 0);
    }

    cout << tests.size() << '\n';
    for (auto [n, k] : tests) {
        cout << n << ' ' << k << '\n';
    }

    return 0;
}