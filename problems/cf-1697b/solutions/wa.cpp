#include <algorithm>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> prices(n);
    for (int& price : prices) std::cin >> price;
    std::sort(prices.begin(), prices.end(), std::greater<int>());
    std::vector<std::uint32_t> prefix(n + 1);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + prices[i];

    while (q--) {
        int x, y;
        std::cin >> x >> y;
        // Reproduce a wrapped 32-bit signed result without signed overflow.
        const std::uint32_t bits = prefix[x] - prefix[x - y];
        long long answer = bits;
        if (bits >= (1ULL << 31)) answer -= (1LL << 32);
        std::cout << answer << '\n';
    }
}
