#include "testlib.h"

#include <iostream>
#include <string>

void printCase(const std::string& s) {
    std::cout << s.size() << '\n' << s << '\n';
}

std::string letters(int n, int alphabet) {
    std::string s(n, 'a');
    char first = 'a' + rnd.next(0, 26 - alphabet);
    for (char& c : s) {
        c = first + rnd.next(0, alphabet - 1);
    }
    return s;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    __testlib_set_binary(stdout);
    std::string mode = opt<std::string>("mode", "small");
    int variant = opt<int>("variant", 0);

    if (mode == "edge") {
        std::cout << "7\n";
        for (const char* s : {"a", "z", "zz", "az", "abcba", "ab", "ba"}) {
            printCase(s);
        }
    } else if (mode == "hack") {
        std::cout << "6\n";
        // Repeated, overlapping, nested, and disjoint required steps.
        for (const char* s : {"aazz", "abdc", "abcz", "cbad", "azaza", "zz"}) {
            printCase(s);
        }
    } else if (mode == "max" && variant == 0) {
        std::cout << "1\n";
        printCase(letters(200'000, 26));
    } else if (mode == "max" && variant == 1) {
        std::cout << "10000\n";
        for (int i = 0; i < 10'000; ++i) {
            printCase(letters(i % 2 == 0 ? 39 : 1, 26));
        }
    } else if (mode == "max") {
        std::cout << "4\n";
        printCase(std::string(50'000, 'a') + std::string(50'000, 'z'));
        printCase("z");
        printCase(std::string(99'998, 'm'));
        printCase("a");
    } else {
        int t = mode == "small" ? 40 : 80;
        int limit = mode == "small" ? 20 : 1500;
        std::cout << t << '\n';
        for (int i = 0; i < t; ++i) {
            std::string s = letters(rnd.next(1, limit), i % 2 == 0 ? 4 : 26);
            if (i % 5 == 0) {
                for (std::size_t j = 0; j < s.size() / 2; ++j) {
                    s[s.size() - 1 - j] = s[j];
                }
            }
            printCase(s);
        }
    }
}
