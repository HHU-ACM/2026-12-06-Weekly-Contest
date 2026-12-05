#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    const int n = inf.readInt(1, 10'000, "n");
    inf.readSpace();
    inf.readInt(1, 10'000, "k");
    inf.readEoln();
    for (int i = 0; i < n; ++i) {
        inf.readInt(1, 10'000'000, "a_i");
        inf.readEoln();
    }
    inf.readEof();
}
