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

    constexpr int limit = 6000, maxValue = 1000000000;
    if (mode == "edge") {
        if (shape == 0) cout << "1\n1 1000000000\n";
        if (shape == 1) cout << "1\n1000000000 1\n";
        if (shape == 2) cout << "5\n1 100\n1 10\n2 2\n1 1\n3 7\n";
    } else if (mode == "random") {
        const int n = rnd.next(1, 13);
        cout << n << '\n';
        for (int i = 0; i < n; ++i) {
            const int level = rnd.next(1, 1 + n / 2);
            const int power = rnd.next(1, 50);
            cout << level << ' ' << power << '\n';
        }
    } else {
        cout << limit << '\n';
        for (int i = 1; i < limit; ++i) {
            const int power = mode == "anti" ? maxValue : rnd.next(1, maxValue);
            cout << 1 << ' ' << power << '\n';
        }
        cout << (mode == "anti" ? limit : limit / 2) << ' ' << maxValue << '\n';
    }
}
