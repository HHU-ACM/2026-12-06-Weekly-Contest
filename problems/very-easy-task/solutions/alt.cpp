#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n, x, y;
    std::cin >> n >> x >> y;
    const long long first = std::min(x, y);

    const long long remaining = n - 1;
    // The two machine workloads cross at y * remaining / (x + y).
    const long long split = y * remaining / (x + y);
    const auto finish = [&](long long copiesOnFirst) {
        return std::max(x * copiesOnFirst, y * (remaining - copiesOnFirst));
    };
    const long long nextSplit = std::min(remaining, split + 1);
    std::cout << first + std::min(finish(split), finish(nextSplit)) << '\n';
}
