#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    constexpr int limit = 1'000'000'000;
    const int n = inf.readInt(1, 100'000, "n");
    inf.readEoln();
    for (int i = 0; i < n; ++i) {
        if (i > 0) inf.readSpace();
        inf.readInt(-limit, limit, "a_i");
    }
    inf.readEoln();

    const int k = inf.readInt(1, 100'000, "k");
    inf.readEoln();
    for (int i = 0; i < k; ++i) {
        const int left = inf.readInt(-limit, limit, "l");
        inf.readSpace();
        const int right = inf.readInt(-limit, limit, "r");
        ensuref(left <= right, "query %d must satisfy l <= r", i + 1);
        inf.readEoln();
    }
    inf.readEof();
}
