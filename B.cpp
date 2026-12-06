#include <bits/stdc++.h>

void solve() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> v1(n), v2(k);
    for (auto &i : v1) std::cin >> i;
    for (auto &i : v2) std::cin >> i;

    std::ranges::sort(v1);

    for (int i=0; i<k; ++i) {

        int ans = std::upper_bound(v1.begin(), v1.end(), v2[i]) - v1.begin();
        std::cout << ans << '\n';
    }
}

int main() {
    solve();
    return 0;
}