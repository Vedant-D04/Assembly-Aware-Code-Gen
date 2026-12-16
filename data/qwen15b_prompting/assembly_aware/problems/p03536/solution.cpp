#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<std::pair<int, int>> participants(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants based on their height in descending order
    std::sort(participants.begin(), participants.end(),
               [](const auto& p1, const auto& p2) { return p1.first > p2.first; });

    int maxParticipants = 0;
    int currentHeight = 0;

    for (const auto& participant : participants) {
        if (participant.first <= currentHeight) {
            currentHeight += participant.second;
            maxParticipants++;
        }
    }

    std::cout << maxParticipants << std::endl;

    return 0;
}
