#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& value : a) std::cin >> value;
    std::sort(a.begin(), a.end());

    int k;
    std::cin >> k;
    struct Event {
        long long threshold;
        int query;
        int sign;
    };
    std::vector<Event> events;
    events.reserve(2 * k);
    for (int i = 0; i < k; ++i) {
        long long left, right;
        std::cin >> left >> right;
        events.push_back({left - 1, i, -1});
        events.push_back({right, i, 1});
    }
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
        return a.threshold < b.threshold;
    });

    int count = 0;
    std::vector<int> answers(k);
    for (const Event& event : events) {
        while (count < n && a[count] <= event.threshold) ++count;
        answers[event.query] += event.sign * count;
    }
    for (int answer : answers) std::cout << answer << '\n';
}
