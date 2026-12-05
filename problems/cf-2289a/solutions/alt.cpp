#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long long x;
        std::cin >> x;
        // Each odd divisor contributes one even divisor for every factor of 2.
        int evenPerOdd = 0;
        while (x % 2 == 0) {
            x /= 2;
            ++evenPerOdd;
        }
        std::cout << (evenPerOdd == 1 ? "No" : "Yes") << '\n';
    }
}
