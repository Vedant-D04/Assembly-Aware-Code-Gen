#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    std::vector<std::pair<int, int>> intervals(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> intervals[i].first >> intervals[i].second;
    }

    // Sort intervals by their starting position
    std::sort(intervals.begin(), intervals.end());

    int total_people = 0;
    int current_end = 0;

    for (const auto& interval : intervals) {
        if (interval.first > current_end) {
            // No overlap, add all people in this interval
            total_people += interval.second - interval.first + 1;
            current_end = interval.second;
        } else if (interval.second > current_end) {
            // Partial overlap, add the remaining people
            total_people += interval.second - current_end;
            current_end = interval.second;
        }
    }

    std::cout << total_people << std::endl;
    return 0;
}
