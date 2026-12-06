#include <bits/stdc++.h>

void solve() {
    int n, q;
    std::cin >> n >> q;

    std::vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;

    int LOG = lg[n];
    std::vector<std::vector<int>> mx(LOG + 1, std::vector<int>(n + 1));
    std::vector<std::vector<int>> mn(LOG + 1, std::vector<int>(n + 1));

    for (int i = 1; i <= n; ++i) {
        std::cin >> mx[0][i];
        mn[0][i] = mx[0][i];
    }

    for (int k = 1; k <= LOG; ++k) {
        int half = 1 << (k - 1);
        for (int i = 1; i + (1 << k) - 1 <= n; ++i) {
            mx[k][i] = std::max(mx[k - 1][i], mx[k - 1][i + half]);
            mn[k][i] = std::min(mn[k - 1][i], mn[k - 1][i + half]);
        }
    }

    while (q--) {
        int l, r;
        std::cin >> l >> r;
        int k = lg[r - l + 1];
        int hi = std::max(mx[k][l], mx[k][r - (1 << k) + 1]);
        int lo = std::min(mn[k][l], mn[k][r - (1 << k) + 1]);
        std::cout << hi - lo << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}
