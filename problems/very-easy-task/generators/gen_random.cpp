#include "testlib.h"
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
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

    int n, x, y;
    if (mode == "edge") {
        n = variant == 0 ? 1 : 2;
        x = variant == 0 ? 10 : 1;
        y = variant == 2 ? 10 : x;
    } else if (mode == "anti") {
        n = 6;
        x = 7;
        y = 7;
    } else if (mode == "max") {
        n = 200'000'000;
        x = 10;
        y = variant == 0 ? 10 : 1;
    } else if (mode == "random") {
        n = rnd.next(3, 100);
        x = rnd.next(1, 10);
        y = rnd.next(1, 10);
    } else {
        quitf(_fail, "unknown mode: %s", mode.c_str());
    }

    std::cout << n << ' ' << x << ' ' << y << '\n';
}
