// Require LF on every platform, including Windows.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const std::string s = inf.readToken("[.#]{2,100000}", "s");
    inf.readEoln();
    const int n = static_cast<int>(s.size());
    const int m = inf.readInt(1, 100000, "m");
    inf.readEoln();
    for (int i = 0; i < m; ++i) {
        const int l = inf.readInt(1, n - 1, "l");
        inf.readSpace();
        inf.readInt(l + 1, n, "r");
        inf.readEoln();
    }
    inf.readEof();
}
