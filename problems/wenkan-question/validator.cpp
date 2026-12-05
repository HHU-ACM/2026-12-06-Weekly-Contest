// Use strict LF line endings on every platform.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int t = inf.readInt(1, 20, "t");
    inf.readEoln();
    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);
        int n = inf.readInt(2, 100, "n");
        inf.readEoln();
        inf.readToken("[a-z]{" + std::to_string(n) + "}", "s");
        inf.readEoln();
    }
    inf.readEof();
}
