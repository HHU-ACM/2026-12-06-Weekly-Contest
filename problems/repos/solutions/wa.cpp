#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> lengths(n);
    for (int& length : lengths) std::cin >> length;

    // Restricts the answer to whole units of length.
    int low = 0;
    int high = *std::max_element(lengths.begin(), lengths.end()) + 1;
    while (high - low > 1) {
        const int mid = low + (high - low) / 2;
        long long count = 0;
        for (int length : lengths) count += length / mid;
        if (count >= k) low = mid;
        else high = mid;
    }
    std::cout << low << '\n';
}
