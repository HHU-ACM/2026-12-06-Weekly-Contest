#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    i64 n;
    std::cin >> n;

    std::string ans = "";

    if (n == 1) ans = "YES";
    else if (n == 2) ans = "NO";
    else {
        if ( (n-2) % 4 == 0) ans = "NO";
        else ans = "YES";
    }

    std::cout << ans << '\n';
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    int t;
    std::cin >> t;
    while (t--) solve();

    return 0;
}