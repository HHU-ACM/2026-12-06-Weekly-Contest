#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

struct Extrema {
    int low = std::numeric_limits<int>::max();
    int high = std::numeric_limits<int>::min();
};

Extrema combine(Extrema a, Extrema b) {
    return {std::min(a.low, b.low), std::max(a.high, b.high)};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<Extrema> tree(2 * n);
    for (int i = n; i < 2 * n; ++i) {
        int h;
        std::cin >> h;
        tree[i] = {h, h};
    }
    for (int i = n - 1; i > 0; --i) tree[i] = combine(tree[2 * i], tree[2 * i + 1]);
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        Extrema range;
        for (int l = a - 1 + n, r = b + n; l < r; l /= 2, r /= 2) {
            if (l % 2) range = combine(range, tree[l++]);
            if (r % 2) range = combine(range, tree[--r]);
        }
        std::cout << range.high - range.low << '\n';
    }
}
