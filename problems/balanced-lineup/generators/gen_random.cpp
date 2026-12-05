#include "testlib.h"
#include <iostream>
#include <string>

using std::cout;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    __testlib_set_binary(stdout);
    std::ios::sync_with_stdio(false);

    const std::string mode = opt<std::string>("mode", "random");
    const int shape = opt<int>("shape", 0);
    ensuref(mode == "random" || mode == "edge" || mode == "max" || mode == "anti",
            "Unknown mode: %s", mode.c_str());
    ensuref(0 <= shape && shape <= 2, "Expected shape in [0, 2]");

    constexpr int maxN = 50000, maxQ = 200000, maxHeight = 1000000;
    if (mode == "edge") {
        if (shape == 0) cout << "1 1\n1000000\n1 1\n";
        if (shape == 1) cout << "4 3\n7\n7\n7\n7\n1 4\n2 2\n2 3\n";
        if (shape == 2) {
            cout << "7 5\n1\n3\n5\n7\n4\n2\n1000000\n"
                    "1 7\n1 4\n2 6\n4 7\n7 7\n";
        }
        return 0;
    }

    const int n = mode == "random" ? rnd.next(1, 40) : maxN;
    const int q = mode == "random" ? rnd.next(1, 50) : maxQ;
    cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) {
        const int height = mode == "anti" ? 1 + (i % 2) * (maxHeight - 1)
                                          : rnd.next(1, maxHeight);
        cout << height << '\n';
    }
    for (int i = 0; i < q; ++i) {
        if (i == 0) {
            cout << 1 << ' ' << n << '\n';
            continue;
        }
        const int l = rnd.next(1, mode == "anti" ? n / 10 : n);
        const int r = rnd.next(mode == "anti" ? n * 9 / 10 : l, n);
        cout << l << ' ' << r << '\n';
    }
}
