#include <iostream>
#include <vector>
#include <queue>
#include <set>

using namespace std;

typedef long long ll;

// Function to calculate the median using two heaps
ll getMedian(priority_queue<ll> &maxHeap, priority_queue<ll, vector<ll>, greater<ll>> &minHeap) {
    if (maxHeap.size() > minHeap.size()) {
        return maxHeap.top();
    }
    return minHeap.top();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<ll> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Set to store all medians
    set<ll> medians;

    // Sliding window to calculate medians of all subsequences
    for (int i = 0; i < N; ++i) {
        priority_queue<ll> maxHeap;
        priority_queue<ll, vector<ll>, greater<ll>> minHeap;
        for (int j = i; j < N; ++j) {
            if (maxHeap.empty() || a[j] <= maxHeap.top()) {
                maxHeap.push(a[j]);
            } else {
                minHeap.push(a[j]);
            }
            // Balance the heaps
            if (maxHeap.size() > minHeap.size() + 1) {
                minHeap.push(maxHeap.top());
                maxHeap.pop();
            } else if (minHeap.size() > maxHeap.size()) {
                maxHeap.push(minHeap.top());
                minHeap.pop();
            }
            // Insert the median into the set
            medians.insert(getMedian(maxHeap, minHeap));
        }
    }

    // Find the median of all medians
    auto it = medians.begin();
    advance(it, medians.size() / 2);
    cout << *it << '\n';

    return 0;
}
