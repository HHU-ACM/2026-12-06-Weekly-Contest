#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n, x, y;
    std::cin >> n >> x >> y;
    long long low = 0;
    long long high = n * std::min(x, y);
    while (low < high) {
        const long long mid = low + (high - low) / 2;
        // Assumes both machines can start at time zero.
        if (mid / x + mid / y >= n) high = mid;
        else low = mid + 1;
    }
    std::cout << low << '\n';
}
