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
        for (int i = 0; i < n - 1; ++i) {
            answer += s[i] != s.back();
        }
        std::cout << answer << '\n';
    }
}
