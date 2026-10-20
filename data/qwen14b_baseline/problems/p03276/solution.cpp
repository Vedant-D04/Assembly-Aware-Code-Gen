#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }

    // Calculate the distance between consecutive candles
    vector<int> distances;
    for (int i = 1; i < N; ++i) {
        distances.push_back(x[i] - x[i - 1]);
    }

    // Sort the distances in descending order
    sort(distances.rbegin(), distances.rend());

    // The minimum time required to light K candles is the sum of the K-1 largest distances
    int min_time = 0;
    for (int i = 0; i < K - 1; ++i) {
        min_time += distances[i];
    }

    cout << min_time << endl;

    return 0;
}
