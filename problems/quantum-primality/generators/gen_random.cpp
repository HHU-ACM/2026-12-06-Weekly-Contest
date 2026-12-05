#include "testlib.h"
#include <iostream>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int T = opt<int>("T", 500000);
    long long L = opt<long long>("L", 100000000000000000LL);
    long long R = opt<long long>("R", 1000000000000000000LL);

    std::ios::sync_with_stdio(false);
    std::cout.tie(nullptr);

    std::cout << T << '\n';
    for (int i = 0; i < T; ++i) {
        std::cout << rnd.next(L, R) << '\n';
    }
    return 0;
}
