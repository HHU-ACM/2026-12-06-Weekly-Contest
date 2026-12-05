#include <algorithm>
#include <string>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::string s;
        std::cin >> n >> s;
        int answer = 0;
        for (char c = 'z'; c > 'a'; --c) {
            // Every mirror pair already agrees above c.
            for (int i = 0; i < n / 2; ++i) {
                char left = s[i];
                char right = s[n - 1 - i];
                if (left != right && std::max(left, right) == c) {
                    std::replace(s.begin(), s.end(), c, static_cast<char>(c - 1));
                    ++answer;
                    break;
                }
            }
        }
        std::cout << answer << '\n';
    }
}
