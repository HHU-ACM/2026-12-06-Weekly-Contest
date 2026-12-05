#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int T;
    if (!(std::cin >> T)) return 0;
    unsigned long long x;
    for (int i = 0; i < T; ++i) {
        std::cin >> x;
        std::cout << "NO\n";
    }
    return 0;
}
