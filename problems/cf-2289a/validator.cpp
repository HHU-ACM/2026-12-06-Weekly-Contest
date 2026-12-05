// Use strict LF line endings on every platform.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int t = inf.readInt(1, 10'000, "t");
    inf.readEoln();
    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);
        inf.readLong(1, 1'000'000'000'000'000'000LL, "x");
        inf.readEoln();
    }
    inf.readEof();
}
