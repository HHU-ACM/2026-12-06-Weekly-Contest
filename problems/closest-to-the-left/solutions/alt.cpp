#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& value : a) std::cin >> value;

    std::vector<std::pair<int, int>> queries(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> queries[i].first;
        queries[i].second = i;
    }
    std::sort(queries.begin(), queries.end());

    std::vector<int> answers(k);
    int count = 0;
    for (const auto& [value, index] : queries) {
        while (count < n && a[count] <= value) ++count;
        answers[index] = count;
    }
    for (int answer : answers) std::cout << answer << '\n';
}
