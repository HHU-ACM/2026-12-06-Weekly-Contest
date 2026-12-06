#include  <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> x(n);
    for (auto &i : x) std::cin >> i;

    std::ranges::sort(x);

    i64 l = 0, r = 1e9, ans = 1e9;

    auto check = [&] (i64 mid) {
        int sum = 1;
        int last = x[0];
        for (int i=1; i<n; ++i) {
            if (x[i] - last >= mid) {
                sum++;
                last = x[i];
            }
        }

        return sum >= m;
    };

    while (l <= r) {
        i64 mid = l + (r - l) / 2;

        if (check(mid)) {
            l = mid + 1;
            ans = mid;
        }
        else r = mid - 1;
    }

    std::cout << ans << '\n';
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}