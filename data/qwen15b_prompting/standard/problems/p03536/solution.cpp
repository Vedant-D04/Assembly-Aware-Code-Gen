#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    std::vector<std::pair<int, int>> participants(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants based on their height in descending order
    std::sort(participants.begin(), participants.end(), [](const auto& a, const auto& b) {
        return a.first > b.first;
    });

    int count = 0;
    int current_height = 0;
    for (const auto& participant : participants) {
        if (participant.first <= current_height + participant.second) {
            count++;
            current_height += participant.second;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
