#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> robots(m);
    for (int i = 0; i < m; ++i) {
        cin >> robots[i].first >> robots[i].second;
    }

    // Sort robot arms by their x-coordinate
    sort(robots.begin(), robots.end());

    // Initialize the result array
    vector<int> result(n, 1); // Each lane can initially receive goods from its own line

    // Process each robot arm
    for (const auto& robot : robots) {
        int x = robot.first;
        int y = robot.second;

        // Increment the count for the lane where the robot can drop goods
        result[y - 1]++;
        if (y < n) {
            result[y]++;
        }
    }

    // Output the result
    for (int i = 0; i < n; ++i) {
        cout << result[i];
        if (i < n - 1) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}
