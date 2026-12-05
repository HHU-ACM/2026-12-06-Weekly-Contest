// Use strict LF line endings on every platform.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int t = inf.readInt(1, 100, "t");
    inf.readEoln();
    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);
        int n = inf.readInt(1, 100, "n");
        inf.readSpace();
        int m = inf.readInt(1, 100, "m");
        inf.readEoln();
        inf.readToken("[a-z]{" + std::to_string(n) + "}", "p");
        inf.readEoln();
        inf.readToken("[a-z]{" + std::to_string(m) + "}", "q");
        inf.readEoln();
    }
    inf.readEof();
}
