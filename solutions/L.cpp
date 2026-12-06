#include <bits/stdc++.h>

void solve() {

    int n, k;
    std::cin >> n >> k;

    std::vector<double> rope(n);
    for (auto &i : rope) std::cin >> i;

    double l = 0.0, r = 1e8, ans = 0;


    auto check = [&] (double mid) {
        int sum = 0;
        for (int i=0; i<n; ++i) {
            sum += rope[i] / mid;
        }

        return sum >= k;
    };

    for (int i = 0; i < 100; ++i) {
        double mid = l + (r - l) / 2.0;
        if (check(mid)) {
            l = mid;
            ans = mid;
        }
        else r = mid;
    }

    std::cout << std::fixed << std::setprecision(10) << ans << '\n';
}

int main() {
    solve();
    return 0;
}