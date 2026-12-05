#include <algorithm>
#include <array>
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
        std::array<int, 27> diff{};
        for (int i = 0; i < n / 2; ++i) {
            int left = s[i] - 'a';
            int right = s[n - 1 - i] - 'a';
            ++diff[std::min(left, right) + 1];
            --diff[std::max(left, right) + 1];
        }

        int answer = 0;
        int covering = 0;
        for (int c = 1; c < 26; ++c) {
            covering += diff[c];
            answer += covering > 0;
        }
        std::cout << answer << '\n';
    }
}
