#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    constexpr long long inf = 4000000000000000000LL;
    std::vector<long long> dp(n + 1, inf);
    dp[1] = 0;
    int highest = 1;
    for (int i = 1; i < n; ++i) {
        int level, power;
        std::cin >> level >> power;
        if (level > highest) continue;

        // Descending order uses each monster at most once.
        for (int k = highest; k >= level; --k) {
            dp[k + 1] = std::min(dp[k + 1], dp[k] + power);
        }
        ++highest;
    }
    int level, power;
    std::cin >> level >> power;
    long long answer = inf;
    for (int k = level; k <= highest; ++k) {
        answer = std::min(answer, dp[k] + power);
    }
    std::cout << (answer == inf ? -1 : answer) << '\n';
}
