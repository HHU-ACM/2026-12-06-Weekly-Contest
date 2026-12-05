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
        long long last = positions.back();
        for (int i = n - 2; i >= 0; --i) {
            if (last - positions[i] >= distance) {
                last = positions[i];
                if (++placed == m) return true;
            }
        }
        return false;
    };

    long long low = 0;
    long long high = (positions.back() - positions.front()) / (m - 1);
    while (low < high) {
        const long long mid = low + (high - low + 1) / 2;
        if (feasible(mid)) low = mid;
        else high = mid - 1;
    }
    std::cout << low << '\n';
}
