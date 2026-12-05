// Require LF on every platform, including Windows.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const int n = inf.readInt(1, 200000, "n");
    inf.readSpace();
    const int q = inf.readInt(1, 200000, "q");
    inf.readEoln();
    for (int i = 0; i < n; ++i) {
        if (i > 0) inf.readSpace();
        inf.readInt(1, 1000000, "p_i");
    }
    inf.readEoln();
    for (int i = 0; i < q; ++i) {
        const int x = inf.readInt(1, n, "x");
        inf.readSpace();
        inf.readInt(1, x, "y");
        inf.readEoln();
    }
    inf.readEof();
}
