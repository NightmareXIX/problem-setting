#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>

using namespace std;

// Swiftly XOR permutes a 64-bit integer
inline uint64_t permute_64(uint64_t x, int V0) {
    if (V0 & 1) x = ((x & 0x5555555555555555ULL) << 1) | ((x & 0xAAAAAAAAAAAAAAAAULL) >> 1);
    if (V0 & 2) x = ((x & 0x3333333333333333ULL) << 2) | ((x & 0xCCCCCCCCCCCCCCCCULL) >> 2);
    if (V0 & 4) x = ((x & 0x0F0F0F0F0F0F0F0FULL) << 4) | ((x & 0xF0F0F0F0F0F0F0F0ULL) >> 4);
    if (V0 & 8) x = ((x & 0x00FF00FF00FF00FFULL) << 8) | ((x & 0xFF00FF00FF00FF00ULL) >> 8);
    if (V0 & 16) x = ((x & 0x0000FFFF0000FFFFULL) << 16) | ((x & 0xFFFF0000FFFF0000ULL) >> 16);
    if (V0 & 32) x = ((x & 0x00000000FFFFFFFFULL) << 32) | ((x & 0xFFFFFFFF00000000ULL) >> 32);
    return x;
}

// Custom Bitset handling 1024 bits exactly tailored for DP reachable states
struct Bitset {
    uint64_t mask[16];
    Bitset() { memset(mask, 0, sizeof(mask)); }
    inline void set(int x) { mask[x >> 6] |= (1ULL << (x & 63)); }
    inline bool test(int x) const { return (mask[x >> 6] >> (x & 63)) & 1; }
    inline void merge(const Bitset& other) {
        for (int k = 0; k < 16; ++k) mask[k] |= other.mask[k];
    }
};

// Permutes the entire Bitset offset given value `V`
inline Bitset permute(const Bitset& S, int V) {
    Bitset res;
    int V_hi = V >> 6;
    int V_lo = V & 63;
    for (int k = 0; k < 16; ++k) {
        if (S.mask[k]) {
            res.mask[k ^ V_hi] = permute_64(S.mask[k], V_lo);
        }
    }
    return res;
}

const int MAXN = 50005;
Bitset tree[131072 * 2];
Bitset dp_arr[MAXN];
int N_pow2;

inline void update_tree(int idx, const Bitset& val) {
    idx += N_pow2;
    tree[idx] = val;
    for (idx /= 2; idx >= 1; idx /= 2) {
        for (int k = 0; k < 16; ++k) {
            tree[idx].mask[k] = tree[2 * idx].mask[k] | tree[2 * idx + 1].mask[k];
        }
    }
}

inline Bitset query_tree(int L, int R) {
    Bitset res;
    for (L += N_pow2, R += N_pow2; L <= R; L /= 2, R /= 2) {
        if (L % 2 == 1) { res.merge(tree[L++]); }
        if (R % 2 == 0) { res.merge(tree[R--]); }
    }
    return res;
}

struct Interval {
    int val, L, R;
    Bitset S;
};

// Main checker using Segment Tree, Intervals & Dynamic Programming
bool check(int L_max, int n, int m, const vector<int>& a) {
    memset(tree, 0, sizeof(Bitset) * 2 * N_pow2);
    
    for (int i = 0; i <= n; ++i) {
        memset(dp_arr[i].mask, 0, sizeof(dp_arr[i].mask));
    }
    
    dp_arr[0].set(0);
    update_tree(0, dp_arr[0]);
    
    Interval intervals[15];
    int num_intervals = 0;
    
    for (int i = 1; i <= n; ++i) {
        // Expand active intervals bitwise representations
        for (int j = 0; j < num_intervals; ++j) {
            intervals[j].val |= a[i];
        }
        intervals[num_intervals++] = {a[i], i - 1, i - 1, dp_arr[i - 1]};
        
        // Merge identical ones iteratively down to <= m + 1 bounds
        Interval merged[15];
        int num_merged = 0;
        for (int j = 0; j < num_intervals; ++j) {
            if (num_merged == 0 || merged[num_merged - 1].val != intervals[j].val) {
                merged[num_merged++] = intervals[j];
            } else {
                merged[num_merged - 1].R = intervals[j].R;
                merged[num_merged - 1].S.merge(intervals[j].S);
            }
        }
        num_intervals = num_merged;
        for (int j = 0; j < num_intervals; ++j) {
            intervals[j] = merged[j];
        }
        
        for (int j = 0; j < num_intervals; ++j) {
            int A = max(intervals[j].L, i - L_max);
            int B = intervals[j].R;
            if (A <= B) {
                Bitset S_to_use;
                // Save massive queries; only query partially captured limits.
                if (A == intervals[j].L) {
                    S_to_use = intervals[j].S;
                } else {
                    S_to_use = query_tree(A, B);
                }
                dp_arr[i].merge(permute(S_to_use, intervals[j].val));
            }
        }
        update_tree(i, dp_arr[i]);
    }
    
    int FULL = (1 << m) - 1;
    return dp_arr[n].test(FULL);
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }
    
    // Fit N_pow2 for iterative Segment Tree bounds 
    N_pow2 = 1;
    while (N_pow2 <= n) N_pow2 *= 2;
    
    int low = 1, high = n, ans = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (check(mid, n, m, a)) {
            ans = mid;
            high = mid - 1; // Seek to see if we can perform a valid setup under an even tighter length cost
        } else {
            low = mid + 1;
        }
    }
    
    cout << ans << "\n";
    return 0;
}