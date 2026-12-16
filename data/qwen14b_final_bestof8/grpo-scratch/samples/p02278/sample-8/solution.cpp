#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }

    // Priority queue to store elements and their indices
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    for (int i = 0; i < n; ++i) {
        pq.push({w[i], i});
    }

    long long cost = 0;
    vector<bool> used(n, false);

    while (pq.size() > 1) {
        // Extract the two smallest elements
        auto [val1, idx1] = pq.top(); pq.pop();
        auto [val2, idx2] = pq.top(); pq.pop();

        // Add the cost of swapping these two elements
        cost += val1 + val2;

        // Mark these elements as used
        used[idx1] = true;
        used[idx2] = true;

        // Insert the sum of these two elements back into the priority queue
        pq.push({val1 + val2, -1});
    }

    cout << cost << endl;
    return 0;
}
