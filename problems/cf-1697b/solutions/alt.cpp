#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    constexpr int maxPrice = 1000000;
    std::vector<int> frequency(maxPrice + 1);
    int highestPrice = 0;
    for (int i = 0; i < n; ++i) {
        int price;
        std::cin >> price;
        ++frequency[price];
        if (price > highestPrice) highestPrice = price;
    }

    // Accumulate the cheapest ranks first, using the price histogram.
    std::vector<long long> cheapest(n + 1);
    int rank = 0;
    for (int price = 1; price <= highestPrice; ++price) {
        for (int copies = frequency[price]; copies > 0; --copies) {
            cheapest[rank + 1] = cheapest[rank] + price;
            ++rank;
        }
    }
    while (q--) {
        int x, y;
        std::cin >> x >> y;
        std::cout << cheapest[n - x + y] - cheapest[n - x] << '\n';
    }
}
