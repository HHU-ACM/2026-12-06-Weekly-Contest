#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n;
    std::cin >> n;
    std::vector<i64> v(n);
    for (auto &i : v) std::cin >> i;
    int k;
    std::cin >> k;


    std::ranges::sort(v);

    while (k--) {
        i64 l, r;
        std::cin >> l >> r;
        i64 ans = 0;

        auto it_l = std::ranges::lower_bound(v, l);
        auto it_r = std::ranges::upper_bound(v, r);

        if (it_l != v.end()) {
            i64 ll = it_l - v.begin();
            i64 rr = (it_r != v.end()? it_r - v.begin() - 1 : n - 1);

            ans = rr - ll + 1;
        }
    
        std::cout << ans << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}