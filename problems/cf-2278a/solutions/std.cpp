#include <array>
#include <string>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::string p, q;
        std::cin >> n >> m >> p >> q;
        std::array<int, 26> diff{};
        for (char c : p) {
            ++diff[c - 'a'];
        }
        for (char c : q) {
            --diff[c - 'a'];
        }

        std::array<int, 26> target{};
        target['s' - 'a'] = target['i' - 'a'] = target['x' - 'a'] = 1;
        std::cout << (diff == target ? "YES" : "NO") << '\n';
    }
}
