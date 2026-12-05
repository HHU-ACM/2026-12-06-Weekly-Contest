#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& value : a) std::cin >> value;

    while (k--) {
        int query;
        std::cin >> query;
        std::cout << std::upper_bound(a.begin(), a.end(), query) - a.begin() << '\n';
    }
}
