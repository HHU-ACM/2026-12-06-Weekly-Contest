#include <algorithm>
#include <iostream>
#include <iomanip>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> lengths(n);
    for (int& length : lengths) std::cin >> length;

    const auto feasible = [&](long double pieceLength) {
        int remaining = k;
        for (int length : lengths) {
            const long double pieces = length / pieceLength;
            if (pieces >= remaining) return true;
            remaining -= static_cast<int>(pieces);
        }
        return false;
    };

    long double low = 0;
    long double high = 10'000'000;
    for (int iteration = 0; iteration < 100; ++iteration) {
        const long double mid = low + (high - low) / 2;
        if (feasible(mid)) low = mid;
        else high = mid;
    }
    const long double ans = low;
    std::cout << std::fixed << std::setprecision(9) << ans << '\n';
}
