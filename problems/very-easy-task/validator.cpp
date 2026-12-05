#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    inf.readInt(1, 200'000'000, "n");
    inf.readSpace();
    inf.readInt(1, 10, "x");
    inf.readSpace();
    inf.readInt(1, 10, "y");
    inf.readEoln();
    inf.readEof();
}
