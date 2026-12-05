#include <algorithm>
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
        q += "six";
        std::sort(p.begin(), p.end());
        std::sort(q.begin(), q.end());
        std::cout << (p == q ? "YES" : "NO") << '\n';
    }
}
