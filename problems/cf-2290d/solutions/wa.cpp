#include <cstdlib>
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
        // This charges the same global operation separately for each pair.
        for (int i = 0; i < n / 2; ++i) {
            answer += std::abs(s[i] - s[n - 1 - i]);
        }
        std::cout << answer << '\n';
    }
}
