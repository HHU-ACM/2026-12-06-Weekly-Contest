#include <bits/stdc++.h>

using i64 = long long;

struct mon {
    i64 lev;
    i64 pow;
};

void solve() {
    int n;
    std::cin >> n;

    std::vector<mon> v(n);
    for (int i=0; i<n; ++i) std::cin >> v[i].lev >> v[i].pow;

    int level = 1;
    int target = v[n-1].lev;
    std::vector<mon> power;

    for (int i=0; i<n; ++i) {
        if (v[i].lev <= level) {
            level++;
            power.push_back(v[i]);
        }
    }

    if (level <= target) {
        std::cout << -1 << '\n';
        return ;
    }

    std::vector<i64> dp(target+1, 1e14);
    dp[1] = 0;

    for (int i=0; i<power.size(); ++i) {
        for (int j=target; j - 1 >= power[i].lev; --j) {
            dp[j] = std::min(dp[j], dp[j - 1] + power[i].pow);
        }
    }

    std::cout << dp[target] + v[n-1].pow << '\n';
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}