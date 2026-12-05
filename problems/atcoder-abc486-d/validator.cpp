// Require LF on every platform, including Windows.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const int n = inf.readInt(1, 6000, "N");
    inf.readEoln();
    for (int i = 0; i < n; ++i) {
        inf.readInt(1, 1000000000, "L_i");
        inf.readSpace();
        inf.readInt(1, 1000000000, "P_i");
        inf.readEoln();
    }
    inf.readEof();
}
