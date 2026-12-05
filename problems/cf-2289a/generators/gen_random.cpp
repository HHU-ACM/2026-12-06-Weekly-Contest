#include "testlib.h"

#include <iostream>
#include <string>
#include <vector>

constexpr long long maxX = 1'000'000'000'000'000'000LL;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    __testlib_set_binary(stdout);
    std::string mode = opt<std::string>("mode", "small");
    int variant = opt<int>("variant", 0);

    if (mode == "edge" || mode == "hack") {
        std::vector<long long> values;
        if (mode == "edge") {
            values = {1, 2, 3, 4, 6, 8, 1LL << 59, (1LL << 59) - 1,
                      maxX - 3, maxX - 2, maxX - 1, maxX};
        } else {
            values = {12, 18, 20, 50, 108, 625, 2'147'483'650LL, 2'147'483'652LL};
        }
        std::cout << values.size() << '\n';
        for (long long x : values) {
            std::cout << x << '\n';
        }
        return 0;
    }

    int t = mode == "max" ? 10'000 : (mode == "small" ? 60 : 200);
    std::cout << t << '\n';
    for (int i = 0; i < t; ++i) {
        long long x;
        if (mode == "small") {
            x = rnd.next(1, 400);
        } else if (variant == 1) {
            int k = i % 60;
            long long power = 1LL << k;
            long long odd = 2 * rnd.next(0LL, (maxX / power - 1) / 2) + 1;
            x = odd * power;
        } else if (variant == 2) {
            x = maxX - i;
        } else {
            x = 4 * rnd.next(0LL, maxX / 4 - 1) + 1 + i % 4;
        }
        std::cout << x << '\n';
    }
}
