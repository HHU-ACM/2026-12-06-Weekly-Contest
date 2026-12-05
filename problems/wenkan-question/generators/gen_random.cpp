#include "testlib.h"

#include <iostream>
#include <string>

void printCase(const std::string& s) {
    std::cout << s.size() << '\n' << s << '\n';
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    __testlib_set_binary(stdout);
    std::string mode = opt<std::string>("mode", "small");
    int variant = opt<int>("variant", 0);

    if (mode == "edge") {
        std::cout << "6\n";
        for (const char* s : {"aa", "az", "za", "zz", "zzz", "aba"}) {
            printCase(s);
        }
    } else if (mode == "hack") {
        std::cout << "5\n";
        for (const char* s : {"aaaab", "baaaa", "aabc", "ccccz", "ababac"}) {
            printCase(s);
        }
    } else {
        int t = mode == "small" ? 12 : 20;
        int limit = mode == "small" ? 10 : 100;
        std::cout << t << '\n';
        for (int i = 0; i < t; ++i) {
            int n = mode == "max" ? 100 : rnd.next(2, limit);
            std::string s(n, 'a');
            if (mode == "max" && variant == 1) {
                char first = 'a' + rnd.next(0, 24);
                s.assign(n, first);
                s.back() = first + 1;
            } else if (mode == "max" && variant == 2) {
                char last = 'a' + rnd.next(0, 24);
                s.assign(n, last);
                if (i % 2 == 0) {
                    s.front() = last + 1;
                }
            } else {
                int alphabet = i % 2 == 0 ? 2 : 26;
                for (char& c : s) {
                    c += rnd.next(0, alphabet - 1);
                }
            }
            printCase(s);
        }
    }
}
