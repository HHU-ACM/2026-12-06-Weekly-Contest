#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int T = inf.readInt(1, 500000, "T");
    inf.readEoln();
    for (int i = 0; i < T; ++i) {
        inf.readLong(1LL, 1000000000000000000LL, "n");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
