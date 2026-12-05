#include <algorithm>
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
    std::vector<int> equalStarts;
    for (int i = 1; i < n; ++i) {
        if (s[i - 1] == s[i]) equalStarts.push_back(i);
    }
    while (m--) {
        int l, r;
        std::cin >> l >> r;
        const auto first = std::lower_bound(equalStarts.begin(), equalStarts.end(), l);
        const auto last = std::lower_bound(first, equalStarts.end(), r);
        std::cout << last - first << '\n';
    }
}
