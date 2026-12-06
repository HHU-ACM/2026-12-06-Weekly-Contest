#include <bits/stdc++.h>

void solve() {
    int n;
    std::string s;
    std::cin >> n >> s;

    int ans = 0;
    for (int i=n-2; i>=0; --i) {
        if (s[i] != s[n-1]) ans++;
    }

    std::cout << ans << '\n';
}

int main() {
    int t;
    std::cin >> t;

    while (t--) solve();
    return 0;
}