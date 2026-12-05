#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, q;
        std::cin >> n >> q;
        std::vector<int> a(n + 1);
        long long sum = 0;
        for (int i = 1; i <= n; ++i) {
            std::cin >> a[i];
            sum += a[i];
        }
        while (q--) {
            int l, r, k;
            std::cin >> l >> r >> k;
            long long replaced = sum;
            for (int i = l; i <= r; ++i) replaced += k - a[i];
            std::cout << (replaced % 2 ? "YES\n" : "NO\n");
        }
    }
}
