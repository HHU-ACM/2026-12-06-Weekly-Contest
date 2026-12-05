#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> height(n);
    for (int& h : height) std::cin >> h;
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        int low = height[a - 1], high = height[a - 1];
        for (int i = a; i < b; ++i) {
            low = std::min(low, height[i]);
            high = std::max(high, height[i]);
        }
        std::cout << high - low << '\n';
    }
}
