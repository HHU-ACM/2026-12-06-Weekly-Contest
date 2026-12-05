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
        std::vector<long long> prefix(n + 1);
        for (int i = 1; i <= n; ++i) {
            int value;
            std::cin >> value;
            prefix[i] = prefix[i - 1] + value;
        }
        while (q--) {
            int l, r, k;
            std::cin >> l >> r >> k;
            const long long sum = prefix[n] - (prefix[r] - prefix[l - 1])
                                  + 1LL * (r - l + 1) * k;
            std::cout << (sum % 2 ? "YES\n" : "NO\n");
        }
    }
}
