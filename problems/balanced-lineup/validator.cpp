// Require LF on every platform, including Windows.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const int n = inf.readInt(1, 50000, "N");
    inf.readSpace();
    const int q = inf.readInt(1, 200000, "Q");
    inf.readEoln();
    for (int i = 0; i < n; ++i) {
        inf.readInt(1, 1000000, "h_i");
        inf.readEoln();
    }
    for (int i = 0; i < q; ++i) {
        const int a = inf.readInt(1, n, "A");
        inf.readSpace();
        inf.readInt(a, n, "B");
        inf.readEoln();
    }
    inf.readEof();
}
