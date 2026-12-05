#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n, x, y;
    std::cin >> n >> x >> y;
    const long long first = std::min(x, y);

    long long low = 0;
    long long high = (n - 1) * first;
    while (low < high) {
        const long long mid = low + (high - low) / 2;
        if (mid / x + mid / y >= n - 1) high = mid;
        else low = mid + 1;
    }
    std::cout << first + low << '\n';
}
