#include <iostream>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> students(N);
    vector<pair<int, int>> checkpoints(M);

    for (int i = 0; i < N; ++i) {
        cin >> students[i].first >> students[i].second;
    }

    for (int i = 0; i < M; ++i) {
        cin >> checkpoints[i].first >> checkpoints[i].second;
    }

    for (const auto& student : students) {
        int min_distance = numeric_limits<int>::max();
        int nearest_checkpoint = -1;

        for (int j = 0; j < M; ++j) {
            int distance = abs(student.first - checkpoints[j].first) + abs(student.second - checkpoints[j].second);
            if (distance < min_distance) {
                min_distance = distance;
                nearest_checkpoint = j + 1;
            }
        }

        cout << nearest_checkpoint << endl;
    }

    return 0;
}
