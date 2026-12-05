#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // Costs above the signed 32-bit range are incorrectly treated as unreachable.
    constexpr int inf = std::numeric_limits<int>::max();
    std::vector<int> dp(n + 1, inf);
    dp[1] = 0;
    for (int i = 1; i < n; ++i) {
        int level, power;
        std::cin >> level >> power;
        for (int k = i; k >= level; --k) {
            if (dp[k] < inf - power) dp[k + 1] = std::min(dp[k + 1], dp[k] + power);
        }
    }
    int level, power;
    std::cin >> level >> power;
    int answer = inf;
    for (int k = level; k <= n; ++k) {
        if (dp[k] < inf - power) answer = std::min(answer, dp[k] + power);
    }
    std::cout << (answer == inf ? -1 : answer) << '\n';
}
