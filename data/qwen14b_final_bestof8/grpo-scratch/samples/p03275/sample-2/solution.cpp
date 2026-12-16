#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Priority queues to maintain the two halves of the sliding window
    priority_queue<int> max_heap; // Max-heap for the lower half
    priority_queue<int, vector<int>, greater<int>> min_heap; // Min-heap for the upper half

    vector<int> medians;

    // Function to rebalance the heaps
    auto balance_heaps = [&]() {
        if (max_heap.size() > min_heap.size() + 1) {
            min_heap.push(max_heap.top());
            max_heap.pop();
        } else if (min_heap.size() > max_heap.size()) {
            max_heap.push(min_heap.top());
            min_heap.pop();
        }
    };

    // Calculate medians for all subarrays
    for (int start = 0; start < N; ++start) {
        max_heap.push(a[start]);
        balance_heaps();

        for (int end = start; end < N; ++end) {
            if (a[end] > max_heap.top()) {
                min_heap.push(a[end]);
            } else {
                max_heap.push(a[end]);
            }
            balance_heaps();

            // The median is the top of the max_heap if sizes are equal or max_heap if sizes differ by one
            int median = max_heap.top();
            medians.push_back(median);

            // Remove the start element from the heaps
            if (a[start] <= max_heap.top()) {
                max_heap.pop();
            } else {
                min_heap.pop();
            }
            balance_heaps();
            ++start;
        }
    }

    // Sort the medians and find the median of medians
    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];

    cout << median_of_medians << endl;

    return 0;
}
