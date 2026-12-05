#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long long x;
        std::cin >> x;
        // This assumes the first player can win only when no even cards exist.
        std::cout << (x % 2 == 1 ? "Yes" : "No") << '\n';
    }
}
