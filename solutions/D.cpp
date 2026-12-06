#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, x, y;
    std::cin >> n >> x >> y;
    if (x > y) std::swap(x, y);

    i64 l = 0, r = LLONG_MAX, ans = 0;

    auto check = [&] (i64 mid) {
        i64 cnt = mid / x + (mid - x) / y;
        
        return cnt >= n;
    };

    while (l <= r) {
        i64 mid = l + (r-l) / 2;

        if (check(mid) ) {
            r = mid - 1;
            ans = mid;
        }
        else l = mid + 1;
    }

    std::cout << ans << '\n';
}

int main() {
    solve();
    return 0;
}