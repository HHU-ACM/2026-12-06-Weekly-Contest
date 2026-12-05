#include "testlib.h"
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    const std::string mode = opt<std::string>("mode", "random");
    const int variant = opt<int>("variant", 0);
    // registerGen incorporates positional seeds into its argv-based seed.
    if (has_opt("seed")) rnd.setSeed(opt<long long>("seed"));

    constexpr int limit = 10'000'000;
    std::vector<int> lengths;
    int k;
    if (mode == "edge") {
        if (variant == 0) {
            lengths = {limit};
            k = 1;
        } else if (variant == 1) {
            lengths = {1};
            k = 10'000;
        } else {
            lengths = {4, 4, 4, 4, 4, 4};
            k = 12;
        }
    } else if (mode == "anti") {
        lengths = {2, 2, 2, 1};
        k = 11;
    } else if (mode == "max") {
        lengths.resize(10'000);
        k = 10'000;
        for (int& length : lengths) {
            length = variant == 0 ? rnd.next(1, limit) : rnd.next(1, 3);
        }
    } else if (mode == "random") {
        lengths.resize(rnd.next(2, 20));
        k = rnd.next(1, 60);
        for (int& length : lengths) length = rnd.next(1, 100);
    } else {
        quitf(_fail, "unknown mode: %s", mode.c_str());
    }

    std::cout << lengths.size() << ' ' << k << '\n';
    for (int length : lengths) std::cout << length << '\n';
}
