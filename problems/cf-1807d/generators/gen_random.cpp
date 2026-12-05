#include "testlib.h"
#include <iostream>
#include <string>

using std::cout;


constexpr int limit = 200000, maxValue = 1000000000;

void emitCase(int n, int q, bool longRanges, int upperValue) {
    cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        const int value = longRanges ? maxValue - (i % 2) : rnd.next(1, upperValue);
        cout << value;
    }
    cout << '\n';
    for (int i = 0; i < q; ++i) {
        if (i == 0) {
            cout << 1 << ' ' << n << ' ' << maxValue - 1 << '\n';
            continue;
        }
        const int l = rnd.next(1, longRanges ? n / 10 : n);
        const int r = rnd.next(longRanges ? n * 9 / 10 : l, n);
        const int k = longRanges ? maxValue - (i % 2) : rnd.next(1, upperValue);
        cout << l << ' ' << r << ' ' << k << '\n';
    }
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    __testlib_set_binary(stdout);
    std::ios::sync_with_stdio(false);

    const std::string mode = opt<std::string>("mode", "random");
    const int shape = opt<int>("shape", 0);
    ensuref(mode == "random" || mode == "edge" || mode == "max" || mode == "anti",
            "Unknown mode: %s", mode.c_str());
    ensuref(0 <= shape && shape <= 2, "Expected shape in [0, 2]");

    if (mode == "edge") {
        if (shape == 0) {
            cout << "1\n1 3\n1000000000\n1 1 1\n1 1 1000000000\n1 1 3\n";
        } else if (shape == 1) {
            cout << "2\n4 4\n1000000000 1 1000000000 3\n"
                    "1 4 999999999\n2 2 4\n1 3 1000000000\n3 4 1\n"
                    "1 2\n1\n1 1 2\n1 1 1\n";
        } else {
            cout << "10000\n";
            for (int tc = 0; tc < 10000; ++tc) emitCase(1, 2, false, maxValue);
        }
    } else if (mode == "random") {
        const int t = rnd.next(1, 6);
        cout << t << '\n';
        for (int tc = 0; tc < t; ++tc) {
            const int n = rnd.next(1, 30), q = rnd.next(1, 35);
            emitCase(n, q, false, 30);
        }
    } else if (mode == "max") {
        cout << "2\n";
        emitCase(limit - 1, limit - 1, false, maxValue);
        emitCase(1, 1, false, maxValue);
    } else {
        cout << "1\n";
        emitCase(limit, limit, true, maxValue);
    }
}
