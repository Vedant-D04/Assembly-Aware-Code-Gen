#include <queue>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> jobs(N);
    for (int i = 0; i < N; ++i) {
        cin >> jobs[i].first >> jobs[i].second;
    }

    // Sort jobs by their completion day
    sort(jobs.begin(), jobs.end());

    // Max-heap to keep track of the maximum rewards
    priority_queue<int> maxHeap;

    int totalReward = 0;
    int day = 0;

    for (const auto& job : jobs) {
        int completionDay = job.first;
        int reward = job.second;

        // If the job can be completed within M days
        if (completionDay <= M) {
            // Push the reward into the max-heap
            maxHeap.push(reward);

            // If the current day exceeds M, remove the job with the smallest reward
            if (day >= M) {
                maxHeap.pop();
            }

            // Increment the day counter
            ++day;
        }
    }

    // Sum up the rewards in the max-heap
    while (!maxHeap.empty()) {
        totalReward += maxHeap.top();
        maxHeap.pop();
    }

    cout << totalReward << endl;

    return 0;
}
