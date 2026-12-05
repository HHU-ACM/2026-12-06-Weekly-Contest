#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const int n = inf.readInt(2, 100'000, "n");
    inf.readSpace();
    const int m = inf.readInt(2, 100'000, "m");
    ensuref(m <= n, "m must not exceed n");
    inf.readEoln();
    for (int i = 0; i < n; ++i) {
        inf.readInt(0, 1'000'000'000, "x_i");
        inf.readEoln();
    }
    inf.readEof();
}
