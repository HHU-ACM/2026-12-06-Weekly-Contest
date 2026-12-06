#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> v(n);
    for (auto &i : v) std::cin >> i;

    std::sort(v.rbegin(), v.rend());
    std::vector<i64> pre(n+1, 0);
    for (int i=1; i<=n; ++i) {
        pre[i] = pre[i-1] + v[i-1];
    }

    while (q--) {
        int x, y;
        std::cin >> x >> y;

        int l = x - y, r = x;
        i64 ans  = 1LL * pre[r] - pre[l];
        
        std::cout << ans << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}