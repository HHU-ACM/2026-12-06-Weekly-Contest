#include <algorithm>
#include <iostream>
#include <iomanip>
#include <queue>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> lengths(n);
    for (int& length : lengths) std::cin >> length;

    struct Fraction {
        int length;
        int pieces;
    };
    const auto less = [](const Fraction& a, const Fraction& b) {
        return 1LL * a.length * b.pieces < 1LL * b.length * a.pieces;
    };
    std::vector<Fraction> candidates;
    candidates.reserve(n);
    for (int length : lengths) candidates.push_back({length, 1});
    std::priority_queue<Fraction, std::vector<Fraction>, decltype(less)>
        queue(less, std::move(candidates));

    for (int rank = 1; rank < k; ++rank) {
        Fraction next = queue.top();
        queue.pop();
        ++next.pieces;
        queue.push(next);
    }
    const Fraction best = queue.top();
    const long double ans = static_cast<long double>(best.length) / best.pieces;
    std::cout << std::fixed << std::setprecision(9) << ans << '\n';
}
