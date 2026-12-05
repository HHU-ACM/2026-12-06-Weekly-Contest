#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    int m;
    std::cin >> s >> m;
    while (m--) {
        int l, r;
        std::cin >> l >> r;
        // Rebuild the prefix counts for this query's substring.
        std::vector<int> prefix(r - l + 1);
        for (int i = l; i < r; ++i) {
            prefix[i - l + 1] = prefix[i - l] + (s[i - 1] == s[i]);
        }
        std::cout << prefix.back() << '\n';
    }
}
