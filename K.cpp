#include <bits/stdc++.h>

void solve() {
    int q;
    std::string s;
  
    std::cin >> s;
    std::cin >> q;
    int len = s.size();
    std::vector<int> pre(len + 1, 0);

    for (int i=len - 2; i>=0; --i) {
        if (s[i] == s[i+1]) {
            pre[i+1] = pre[i+2] + 1;
        }
        else pre[i+1] = pre[i+2];
    }

    while (q--) {
        int l, r;
        std::cin >> l >> r;

        int ans = pre[l] - pre[r];
        std::cout << ans << '\n';
    }
}

int main() {
    solve();
    return 0;
}