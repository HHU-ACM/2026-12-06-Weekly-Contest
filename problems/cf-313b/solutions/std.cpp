#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    int m;
    std::cin >> s >> m;
    const int n = static_cast<int>(s.size());
    std::vector<int> prefix(n + 1);
    for (int i = 2; i <= n; ++i) {
        prefix[i] = prefix[i - 1] + (s[i - 2] == s[i - 1]);
    }
    while (m--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << prefix[r] - prefix[l] << '\n';
    }
}
