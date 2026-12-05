#include "testlib.h"
#include <algorithm>
#include <cctype>
#include <string>

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);
    int T = inf.readInt(1, 2000000, "T");

    long long correct = 0;
    for (int i = 1; i <= T; ++i) {
        std::string expected = ans.readWord();
        if (ouf.seekEof()) {
            quitf(_wa, "Unexpected EOF at query %d (expected %d answers)", i, T);
        }
        std::string got = ouf.readWord();
        std::string up = got;
        for (char& c : up) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        if (up != "YES" && up != "NO") {
            quitf(_wa, "Invalid token '%s' at query %d (expected YES or NO)", got.c_str(), i);
        }
        for (char& c : expected) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        if (up == expected) {
            ++correct;
        }
    }

    if (!ouf.seekEof()) {
        quitf(_wa, "Extra output found after %d answers", T);
    }

    double pct = 100.0 * static_cast<double>(correct) / static_cast<double>(T);
    if (T < 100) {
        quitf(_ok, "Sample format OK (accuracy %.2f%%, %lld/%d)", pct, correct, T);
    }
    if (correct * 100LL >= static_cast<long long>(T) * 97LL) {
        quitf(_ok, "Accuracy %.4f%% (%lld/%d >= 97%%)", pct, correct, T);
    } else {
        quitf(_wa, "Accuracy too low: %.4f%% (%lld/%d < 97%%)", pct, correct, T);
    }
}
