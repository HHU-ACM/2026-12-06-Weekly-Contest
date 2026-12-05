#include "testlib.h"

#include <iostream>
#include <string>

std::string letters(int length, int alphabet) {
    std::string s(length, 'a');
    for (char& c : s) {
        c += rnd.next(0, alphabet - 1);
    }
    return s;
}

void printCase(const std::string& p, const std::string& q) {
    std::cout << p.size() << ' ' << q.size() << '\n' << p << '\n' << q << '\n';
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    __testlib_set_binary(stdout);
    std::string mode = opt<std::string>("mode", "small");
    int variant = opt<int>("variant", 0);

    if (mode == "edge") {
        std::cout << "6\n";
        printCase("a", "a");
        printCase("a", "z");
        printCase("xisa", "a");
        printCase("xiss", "s");
        printCase("six", "six");
        printCase("six", "sixsix");
        return 0;
    }
    if (mode == "hack") {
        std::cout << "4\n";
        printCase("sixab", "ab");
        printCase("sixaa", "ab");
        printCase("sixaa", "a");
        printCase("six", "a");
        return 0;
    }

    int t = mode == "max" ? 100 : (mode == "small" ? 30 : 50);
    int limit = mode == "small" ? 10 : 100;
    std::cout << t << '\n';
    for (int i = 0; i < t; ++i) {
        int alphabet = variant == 1 ? 2 : 26;
        if ((mode == "max" && variant == 2) || i % 3 == 2) {
            int n = mode == "max" ? 100 : rnd.next(1, limit);
            int m = mode == "max" ? 100 : rnd.next(1, limit);
            std::string p = letters(n, alphabet);
            std::string q = letters(m, alphabet);
            printCase(p, q);
            continue;
        }
        int m = mode == "max" ? 97 : rnd.next(1, limit - 3);
        std::string q = letters(m, alphabet);
        std::string p = q + "six";
        if (i % 3 == 1) {
            p[m] = 'a';
        }
        shuffle(p.begin(), p.end());
        shuffle(q.begin(), q.end());
        printCase(p, q);
    }
}
