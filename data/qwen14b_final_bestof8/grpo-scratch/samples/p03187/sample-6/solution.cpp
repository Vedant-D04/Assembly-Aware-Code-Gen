#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for (long long &x : X) {
        cin >> x;
    }

    // Sort the coordinates of the trees
    sort(X.begin(), X.end());

    // Initialize the maximum distance
    long long max_distance = 0;

    // Consider both directions: clockwise and counter-clockwise
    // Start from the first tree and walk counter-clockwise
    long long current_position = 0;
    for (const long long &x : X) {
        long long distance = x - current_position;
        max_distance = max(max_distance, distance);
        current_position = x;
    }
    // Walk from the last tree to the end of the lake and then to the start
    max_distance = max(max_distance, L - X.back() + X.front());

    // Now consider starting from the last tree and walking clockwise
    current_position = L;
    for (auto it = X.rbegin(); it != X.rend(); ++it) {
        long long distance = current_position - *it;
        max_distance = max(max_distance, distance);
        current_position = *it;
    }
    // Walk from the first tree to the start of the lake and then to the end
    max_distance = max(max_distance, X.front() + L - X.back());

    cout << max_distance << endl;

    return 0;
}
