#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long long x;
        std::cin >> x;
        std::cout << (x % 4 != 2 ? "Yes" : "No") << '\n';
    }
}
