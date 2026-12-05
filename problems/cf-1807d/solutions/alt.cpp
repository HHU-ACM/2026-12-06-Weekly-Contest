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
        std::vector<int> left(n + 2), right(n + 2);
        for (int i = 1; i <= n; ++i) {
            int value;
            std::cin >> value;
            right[i] = value & 1;
            left[i] = left[i - 1] ^ right[i];
        }
        for (int i = n; i >= 1; --i) right[i] ^= right[i + 1];
        while (q--) {
            int l, r, k;
            std::cin >> l >> r >> k;
            const int outside = left[l - 1] ^ right[r + 1];
            const int inside = (1 ^ ((l ^ r) & 1)) & (k & 1);
            std::cout << ((outside ^ inside) ? "Yes\n" : "No\n");
        }
    }
}
