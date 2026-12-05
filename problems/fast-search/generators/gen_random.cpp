#include "testlib.h"
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <utility>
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
    std::vector<int> a;
    std::vector<std::pair<int, int>> queries;
    if (mode == "edge") {
        if (variant == 0) {
            a = {0};
            queries = {{0, 0}};
        } else if (variant == 1) {
            a = {8, 8, 8, 8};
            queries = {{-limit, 7}, {8, 8}, {9, limit}, {-limit, limit}};
        } else {
            a = {limit, -limit, limit, 0, -limit};
            queries = {{limit, limit}, {-limit, -limit}, {-1, 1}, {-limit, limit}};
        }
    } else if (mode == "anti") {
        a = {9, -5, 3, 9, 0, -5, 9};
        queries = {{0, 9}, {-5, -5}, {9, 9}, {4, 8}, {-5, 9}};
    } else if (mode == "random" || mode == "max") {
        const bool full = mode == "max";
        a.resize(full ? 100'000 : rnd.next(2, 20));
        queries.resize(full ? 100'000 : rnd.next(2, 25));
        const int spread = full && variant == 0 ? limit : 15;
        for (int& value : a) value = rnd.next(-spread, spread);
        for (auto& [left, right] : queries) {
            left = rnd.next(-spread, spread);
            right = rnd.next(-spread, spread);
            if (left > right) std::swap(left, right);
        }
        queries.front() = {a.front(), a.front()};
    } else {
        quitf(_fail, "unknown mode: %s", mode.c_str());
    }

    std::cout << a.size() << '\n';
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << a[i];
    }
    std::cout << '\n' << queries.size() << '\n';
    for (const auto& [left, right] : queries) {
        std::cout << left << ' ' << right << '\n';
    }
}
