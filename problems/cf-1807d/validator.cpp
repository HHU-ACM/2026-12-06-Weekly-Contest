// Require LF on every platform, including Windows.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const int limit = 200000;
    const int t = inf.readInt(1, 10000, "t");
    inf.readEoln();
    int sumN = 0, sumQ = 0;
    for (int tc = 0; tc < t; ++tc) {
        const int n = inf.readInt(1, limit, "n");
        inf.readSpace();
        const int q = inf.readInt(1, limit, "q");
        inf.readEoln();
        sumN += n;
        sumQ += q;
        ensuref(sumN <= limit, "Sum of n exceeds %d", limit);
        ensuref(sumQ <= limit, "Sum of q exceeds %d", limit);
        for (int i = 0; i < n; ++i) {
            if (i > 0) inf.readSpace();
            inf.readInt(1, 1000000000, "a_i");
        }
        inf.readEoln();
        for (int i = 0; i < q; ++i) {
            const int l = inf.readInt(1, n, "l");
            inf.readSpace();
            inf.readInt(l, n, "r");
            inf.readSpace();
            inf.readInt(1, 1000000000, "k");
            inf.readEoln();
        }
    }
    inf.readEof();
}
