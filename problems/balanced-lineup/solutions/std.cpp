#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> logarithm(n + 1);
    for (int len = 2; len <= n; ++len) logarithm[len] = logarithm[len / 2] + 1;

    std::vector<std::vector<int>> low(logarithm[n] + 1, std::vector<int>(n));
    auto high = low;
    for (int i = 0; i < n; ++i) {
        std::cin >> low[0][i];
        high[0][i] = low[0][i];
    }
    for (int k = 1; k <= logarithm[n]; ++k) {
        const int half = 1 << (k - 1);
        for (int i = 0; i + 2 * half <= n; ++i) {
            low[k][i] = std::min(low[k - 1][i], low[k - 1][i + half]);
            high[k][i] = std::max(high[k - 1][i], high[k - 1][i + half]);
        }
    }
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        const int k = logarithm[b - a + 1];
        const int left = a - 1, right = b - (1 << k);
        const int minimum = std::min(low[k][left], low[k][right]);
        const int maximum = std::max(high[k][left], high[k][right]);
        std::cout << maximum - minimum << '\n';
    }
}
