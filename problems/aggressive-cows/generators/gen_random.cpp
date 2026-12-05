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

    constexpr int limit = 1'000'000'000;
    std::vector<int> positions;
    int m;
    if (mode == "edge") {
        if (variant == 0) {
            positions = {limit, 0};
            m = 2;
        } else if (variant == 1) {
            positions = {6, 6, 6, 6, 6};
            m = 5;
        } else {
            positions = {11, 0, 5, 10, 4};
            m = 5;
        }
    } else if (mode == "anti") {
        positions = {20, 0, 15, 5, 10};
        m = 3;
    } else if (mode == "max") {
        positions.resize(100'000);
        m = variant == 0 ? 50'000 : 100'000;
        for (int& position : positions) {
            position = variant == 0 ? rnd.next(0, limit) : rnd.next(0, 10'000);
        }
        positions.front() = limit;
        positions.back() = 0;
    } else if (mode == "random") {
        const int n = rnd.next(2, 12);
        positions.resize(n);
        m = rnd.next(2, n);
        for (int& position : positions) position = rnd.next(0, 60);
    } else {
        quitf(_fail, "unknown mode: %s", mode.c_str());
    }

    std::cout << positions.size() << ' ' << m << '\n';
    for (int position : positions) std::cout << position << '\n';
}
