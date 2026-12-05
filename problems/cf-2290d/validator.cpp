// Use strict LF line endings on every platform.
#define FOR_LINUX
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int t = inf.readInt(1, 10'000, "t");
    int sumN = 0;
    inf.readEoln();
    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);
        int n = inf.readInt(1, 200'000, "n");
        inf.readEoln();
        sumN += n;
        ensuref(sumN <= 200'000, "sum of n exceeds 200000");
        std::string s = inf.readToken();
        ensuref(s.size() == static_cast<std::size_t>(n), "s must have length %d", n);
        for (char c : s) {
            ensuref(c >= 'a' && c <= 'z', "s must contain only lowercase letters");
        }
        inf.readEoln();
    }
    inf.readEof();
}
