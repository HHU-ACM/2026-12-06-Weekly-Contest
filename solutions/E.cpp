#include <bits/stdc++.h>

void solve() {
    int n;
    std::string s;
    std::cin >> n >> s;

    bool vis[26] = {false};

    int l = 0, r = n-1;

    while (l < r) {
        if (s[l] > s[r] ) std::swap(s[l], s[r]);

        for (int i=s[l] - 'a'; i<s[r] - 'a'; ++i) vis[i] = true;
        l++;
        r--;
    }

    int ans = 0;

    for (int i=0; i<26; ++i) {
        if (vis[i]) ans++;
    }

    std::cout << ans << '\n';
}

int main() {
    int t;
    std::cin >> t;
    
    while (t--) solve();
    return 0;
}