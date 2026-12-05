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

    constexpr int limit = 100000;
    if (mode == "edge") {
        if (shape == 0) cout << ".#\n1\n1 2\n";
        if (shape == 1) cout << "##\n1\n1 2\n";
        if (shape == 2) cout << ".###..#\n5\n1 7\n1 2\n2 4\n4 5\n5 7\n";
        return 0;
    }

    const int n = mode == "random" ? rnd.next(2, 40) : limit;
    const int m = mode == "random" ? rnd.next(1, 50) : limit;
    for (int i = 0; i < n; ++i) {
        cout << (mode == "anti" || rnd.next(0, 1) == 0 ? '.' : '#');
    }
    cout << '\n' << m << '\n';
    for (int i = 0; i < m; ++i) {
        if (i == 0) {
            cout << 1 << ' ' << n << '\n';
            continue;
        }
        const int l = rnd.next(1, mode == "anti" ? n / 10 : n - 1);
        const int r = rnd.next(mode == "anti" ? n * 9 / 10 : l + 1, n);
        cout << l << ' ' << r << '\n';
    }
}
