#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> level(n), power(n);
    for (int i = 0; i < n; ++i) std::cin >> level[i] >> power[i];
    const int requiredWins = level.back() - 1;
    if (requiredWins >= n) {
        std::cout << "-1\n";
        return 0;
    }

    // For a fixed win count, store the minimum cost for every prefix.
    constexpr long long inf = 4000000000000000000LL;
    std::vector<long long> prev(n), next(n, inf);
    for (int wins = 1; wins <= requiredWins; ++wins) {
        next[wins - 1] = inf;
        for (int i = wins; i < n; ++i) {
            next[i] = next[i - 1];
            if (level[i - 1] <= wins) {
                next[i] = std::min(next[i], prev[i - 1] + power[i - 1]);
            }
        }
        prev.swap(next);
    }
    const long long cost = prev.back();
    std::cout << (cost == inf ? -1 : cost + power.back()) << '\n';
}
