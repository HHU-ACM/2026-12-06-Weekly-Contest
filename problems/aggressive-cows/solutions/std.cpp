#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long long> positions(n);
    for (long long& position : positions) std::cin >> position;
    std::sort(positions.begin(), positions.end());

    const auto feasible = [&](long long distance) {
        int placed = 1;
        long long last = positions.front();
        for (int i = 1; i < n; ++i) {
            if (positions[i] - last >= distance) {
                last = positions[i];
                if (++placed == m) return true;
            }
        }
        return false;
    };

    long long low = 0;
    long long high = positions.back() - positions.front() + 1;
    while (high - low > 1) {
        const long long mid = low + (high - low) / 2;
        if (feasible(mid)) low = mid;
        else high = mid;
    }
    std::cout << low << '\n';
}
