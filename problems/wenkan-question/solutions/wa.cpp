#include <algorithm>
#include <array>
#include <string>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::string s;
        std::cin >> n >> s;
        // This assumes the final letter can be chosen freely.
        std::array<int, 26> count{};
        for (char c : s) {
            ++count[c - 'a'];
        }
        std::cout << n - *std::max_element(count.begin(), count.end()) << '\n';
    }
}
