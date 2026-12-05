#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& value : a) std::cin >> value;
    std::sort(a.begin(), a.end());

    int k;
    std::cin >> k;
    while (k--) {
        int left, right;
        std::cin >> left >> right;
        // Treats the upper endpoint as exclusive.
        const auto first = std::lower_bound(a.begin(), a.end(), left);
        const auto last = std::lower_bound(a.begin(), a.end(), right);
        std::cout << last - first << '\n';
    }
}
