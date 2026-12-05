#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    constexpr int limit = 2'000'000'000;
    const int n = inf.readInt(1, 100'000, "n");
    inf.readSpace();
    const int k = inf.readInt(1, 100'000, "k");
    inf.readEoln();

    int previous = -limit;
    for (int i = 0; i < n; ++i) {
        if (i > 0) inf.readSpace();
        const int value = inf.readInt(-limit, limit, "a_i");
        ensuref(value >= previous, "a[%d] must be at least a[%d]", i + 1, i);
        previous = value;
    }
    inf.readEoln();

    for (int i = 0; i < k; ++i) {
        if (i > 0) inf.readSpace();
        inf.readInt(-limit, limit, "q_i");
    }
    inf.readEoln();
    inf.readEof();
}
