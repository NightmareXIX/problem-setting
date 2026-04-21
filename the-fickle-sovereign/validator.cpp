#include "testlib.h"

using namespace std;

int main(int argc, char* argv[]) {
    // Initialize the validator
    registerValidation(argc, argv);

    // Read the number of test cases
    int t = inf.readInt(1, 100000, "t");
    inf.readEoln();

    int sum_n = 0;
    int sum_m = 0;

    for (int i = 1; i <= t; i++) {
        // Read N, M, K
        // FIXED: N and M bounds updated to 200000 to match global constraints
        int n = inf.readInt(2, 200000, "n");
        inf.readSpace();
        int m = inf.readInt(0, 200000, "m"); 
        inf.readSpace();
        int k = inf.readInt(0, 10, "k");
        inf.readEoln();

        sum_n += n;
        sum_m += m;

        // Enforce the global sum constraints
        inf.ensuref(sum_n <= 200000, "Sum of N across test cases exceeds 200,000");
        inf.ensuref(sum_m <= 200000, "Sum of M across test cases exceeds 200,000");

        // Read the banquet costs for each of the N cities
        for (int j = 1; j <= n; j++) {
            inf.readInt(0, 1000000000, "J_i");
            inf.readSpace();
            inf.readInt(0, 1000000000, "G_i");
            inf.readEoln();
        }

        // Read the M roads
        for (int j = 1; j <= m; j++) {
            int u = inf.readInt(1, n, "u");
            inf.readSpace();
            int v = inf.readInt(1, n, "v");
            inf.readEoln();
            
            // Usually, simple path problems prohibit self-loops in validation
            inf.ensuref(u != v, "Self-loops are not allowed (u=%d, v=%d)", u, v);
        }
    }

    // Ensure there is no trailing garbage data at the end of the file
    inf.readEof();
    
    return 0;
}