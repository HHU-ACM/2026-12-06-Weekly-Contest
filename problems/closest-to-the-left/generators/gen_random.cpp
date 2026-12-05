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

    constexpr int limit = 2'000'000'000;
    std::vector<int> a;
    std::vector<int> queries;
    if (mode == "edge") {
        if (variant == 0) {
            a = {0};
            queries = {0};
        } else if (variant == 1) {
            a = {5, 5, 5, 5};
            queries = {-limit, 4, 5, 6, limit};
        } else {
            a = {-limit, -limit, -1, 1, limit};
            queries = {-limit, -limit + 1, 0, limit - 1, limit};
        }
    } else if (mode == "anti") {
        a = {-9, -2, -2, -2, 0, 7, 7, 11};
        queries = {-10, -9, -2, 7, 6, 11, 12, -2};
    } else if (mode == "random" || mode == "max") {
        const bool full = mode == "max";
        a.resize(full ? 100'000 : rnd.next(2, 20));
        queries.resize(full ? 100'000 : rnd.next(2, 25));
        const int spread = full && variant == 0 ? limit : 15;
        for (int& value : a) value = static_cast<int>(rnd.next(-1LL * spread, 1LL * spread));
        for (int& value : queries) value = static_cast<int>(rnd.next(-1LL * spread, 1LL * spread));
        queries.front() = a.front();
        std::sort(a.begin(), a.end());
    } else {
        quitf(_fail, "unknown mode: %s", mode.c_str());
    }

    std::cout << a.size() << ' ' << queries.size() << '\n';
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << a[i];
    }
    std::cout << '\n';
    for (std::size_t i = 0; i < queries.size(); ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << queries[i];
    }
    std::cout << '\n';
}
