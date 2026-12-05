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
        for (int i = n - 2; i >= 0; --i) {
            if (s[i] != s[i + 1]) {
                s[i] = s[i + 1];
                ++answer;
            }
        }
        std::cout << answer << '\n';
    }
}
