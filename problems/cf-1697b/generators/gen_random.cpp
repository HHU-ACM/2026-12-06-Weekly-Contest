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

    constexpr int limit = 200000, maxPrice = 1000000;
    int n = 0, q = 0;
    if (mode == "edge") {
        if (shape == 0) {
            cout << "1 1\n1000000\n1 1\n";
        } else if (shape == 1) {
            cout << "5 4\n7 7 7 7 7\n1 1\n5 5\n5 1\n4 2\n";
        } else {
            cout << "6 5\n1 1000000 1 1000000 2 2\n2 2\n3 1\n6 1\n6 6\n5 3\n";
        }
        return 0;
    }
    if (mode == "random") {
        n = rnd.next(1, 12);
        q = rnd.next(1, 30);
    } else {
        n = q = limit;
    }

    cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) {
        int price = maxPrice;
        if (mode == "random") price = rnd.next(1, 20);
        if (mode == "max") price = rnd.next(1, maxPrice);
        if (i > 0) cout << ' ';
        cout << price;
    }
    cout << '\n';
    for (int i = 0; i < q; ++i) {
        if (i == 0) {
            cout << n << ' ' << n << '\n';
        } else if (mode == "anti") {
            const int x = rnd.next(n / 2, n);
            cout << x << ' ' << rnd.next(x / 2, x) << '\n';
        } else {
            const int x = rnd.next(1, n);
            cout << x << ' ' << rnd.next(1, x) << '\n';
        }
    }
}
