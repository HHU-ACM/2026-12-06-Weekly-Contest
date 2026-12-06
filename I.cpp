#include <bits/stdc++.h>

void solve() {
    int a, b;
    std::cin >> a >> b;

    std::string s1, s2;
    std::cin >> s1 >> s2;
    s2 += "six";

    std::ranges::sort(s1);
    std::ranges::sort(s2);

    std::cout << (s1 == s2? "YES" : "NO") << '\n';

}

int main() {

    int t;
    std::cin >> t;

    while (t--) solve();
    return 0;
}