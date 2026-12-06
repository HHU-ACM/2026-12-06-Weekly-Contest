#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, q;
    std::cin >> n >> q;

    std::vector<int> v(n);
    std::vector<i64> pre(n + 1, 0);

    for (int i=0; i<n; ++i) {
        std::cin >> v[i];
        pre[i+1] = 1LL * pre[i] + v[i];
    }
    

    while (q--) {
        i64 sum = pre[n];
        int l, r, k;
        std::cin >> l >> r >> k;

        i64 changing = pre[r] - pre[l - 1];
        sum = sum - changing + k * ( r - l + 1 );

        std::cout << (sum % 2? "YES" : "NO") << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    int t;
    std::cin >> t;

    while (t--) solve();

    return 0;
}