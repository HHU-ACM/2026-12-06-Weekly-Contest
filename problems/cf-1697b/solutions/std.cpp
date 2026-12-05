#include <algorithm>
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

    std::vector<long long> prefix(n + 1);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + prices[i];
    while (q--) {
        int x, y;
        std::cin >> x >> y;
        std::cout << prefix[x] - prefix[x - y] << '\n';
    }
}
