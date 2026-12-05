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
        // Counts elements strictly below the query.
        std::cout << std::lower_bound(a.begin(), a.end(), query) - a.begin() << '\n';
    }
}
