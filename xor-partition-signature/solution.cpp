#include <bits/stdc++.h>
using namespace std;

static const int MAX_MASKS = 1 << 10;   // because m <= 10
static const int MAX_WORDS = MAX_MASKS / 64; // 1024 / 64 = 16

int n, m;
vector<int> a;
int MASK_CNT, WORDS, FULL_MASK;

struct SigSet {
    array<unsigned long long, MAX_WORDS> w{};

    void clear() {
        for (int i = 0; i < MAX_WORDS; i++) w[i] = 0ULL;
    }

    bool empty() const {
        for (int i = 0; i < WORDS; i++) {
            if (w[i]) return false;
        }
        return true;
    }

    void setBit(int bit) {
        w[bit >> 6] |= (1ULL << (bit & 63));
    }

    bool testBit(int bit) const {
        return (w[bit >> 6] >> (bit & 63)) & 1ULL;
    }

    void orEq(const SigSet &other) {
        for (int i = 0; i < WORDS; i++) w[i] |= other.w[i];
    }
};

struct SegTree {
    int base;
    vector<SigSet> tree;

    void init(int npos) {
        base = 1;
        while (base < npos) base <<= 1;
        tree.assign(base << 1, SigSet());
    }

    void update(int pos, const SigSet &val) {
        int p = pos + base;
        tree[p] = val;
        for (p >>= 1; p; p >>= 1) {
            for (int i = 0; i < WORDS; i++) {
                tree[p].w[i] = tree[p << 1].w[i] | tree[p << 1 | 1].w[i];
            }
        }
    }

    SigSet query(int l, int r) const {
        SigSet leftRes, rightRes;
        if (l > r) return leftRes;
        l += base;
        r += base;
        while (l <= r) {
            if (l & 1) {
                leftRes.orEq(tree[l]);
                l++;
            }
            if (!(r & 1)) {
                rightRes.orEq(tree[r]);
                r--;
            }
            l >>= 1;
            r >>= 1;
        }
        leftRes.orEq(rightRes);
        return leftRes;
    }
};

// Apply permutation "index -> index xor (1<<b)" on the 2^m-bit bitset.
static inline void toggleIndexBit(SigSet &bs, int b) {
    if (b == 0) {
        const unsigned long long A = 0x5555555555555555ULL;
        const unsigned long long B = 0xAAAAAAAAAAAAAAAAULL;
        for (int i = 0; i < WORDS; i++) {
            unsigned long long x = bs.w[i];
            bs.w[i] = ((x & A) << 1) | ((x & B) >> 1);
        }
    } else if (b == 1) {
        const unsigned long long A = 0x3333333333333333ULL;
        const unsigned long long B = 0xCCCCCCCCCCCCCCCCULL;
        for (int i = 0; i < WORDS; i++) {
            unsigned long long x = bs.w[i];
            bs.w[i] = ((x & A) << 2) | ((x & B) >> 2);
        }
    } else if (b == 2) {
        const unsigned long long A = 0x0F0F0F0F0F0F0F0FULL;
        const unsigned long long B = 0xF0F0F0F0F0F0F0F0ULL;
        for (int i = 0; i < WORDS; i++) {
            unsigned long long x = bs.w[i];
            bs.w[i] = ((x & A) << 4) | ((x & B) >> 4);
        }
    } else if (b == 3) {
        const unsigned long long A = 0x00FF00FF00FF00FFULL;
        const unsigned long long B = 0xFF00FF00FF00FF00ULL;
        for (int i = 0; i < WORDS; i++) {
            unsigned long long x = bs.w[i];
            bs.w[i] = ((x & A) << 8) | ((x & B) >> 8);
        }
    } else if (b == 4) {
        const unsigned long long A = 0x0000FFFF0000FFFFULL;
        const unsigned long long B = 0xFFFF0000FFFF0000ULL;
        for (int i = 0; i < WORDS; i++) {
            unsigned long long x = bs.w[i];
            bs.w[i] = ((x & A) << 16) | ((x & B) >> 16);
        }
    } else if (b == 5) {
        for (int i = 0; i < WORDS; i++) {
            unsigned long long x = bs.w[i];
            bs.w[i] = (x << 32) | (x >> 32);
        }
    } else {
        // swap word-blocks
        int block = 1 << (b - 6); // size in 64-bit words
        for (int start = 0; start < WORDS; start += (block << 1)) {
            for (int j = 0; j < block; j++) {
                swap(bs.w[start + j], bs.w[start + block + j]);
            }
        }
    }
}

// Return the bitset S transformed to { x xor val | x in S }.
static inline SigSet xorPermute(SigSet s, int val) {
    for (int b = 0; b < m; b++) {
        if ((val >> b) & 1) toggleIndexBit(s, b);
    }
    return s;
}

bool check(int x) {
    SegTree seg;
    seg.init(n + 1); // positions 0..n

    SigSet dp0;
    dp0.setBit(0);
    seg.update(0, dp0);

    vector<pair<int,int>> prev, cur;
    // pair = {or_value, leftmost_start}, ordered by decreasing start range

    for (int i = 1; i <= n; i++) {
        cur.clear();
        cur.push_back({a[i], i});

        for (auto [v, leftStart] : prev) {
            int nv = v | a[i];
            if (cur.back().first == nv) {
                cur.back().second = leftStart; // extend farther left
            } else {
                cur.push_back({nv, leftStart});
            }
        }

        SigSet dpi;
        int minStartAllowed = i - x + 1;
        if (minStartAllowed < 1) minStartAllowed = 1;

        for (int t = 0; t < (int)cur.size(); t++) {
            int orVal = cur[t].first;
            int leftmost = cur[t].second;
            int rightmost = (t == 0 ? i : cur[t - 1].second - 1);

            int L = max(leftmost, minStartAllowed);
            int R = rightmost;
            if (L > R) continue;

            // previous cut p = start - 1
            SigSet got = seg.query(L - 1, R - 1);
            if (got.empty()) continue;

            SigSet shifted = xorPermute(got, orVal);
            dpi.orEq(shifted);
        }

        seg.update(i, dpi);
        prev.swap(cur);
    }

    SigSet last = seg.query(n, n);
    return last.testBit(FULL_MASK);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    MASK_CNT = 1 << m;
    WORDS = (MASK_CNT + 63) >> 6;
    FULL_MASK = MASK_CNT - 1;

    if (!check(n)) {
        cout << -1 << '\n';
        return 0;
    }

    int lo = 1, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << '\n';
    return 0;
}