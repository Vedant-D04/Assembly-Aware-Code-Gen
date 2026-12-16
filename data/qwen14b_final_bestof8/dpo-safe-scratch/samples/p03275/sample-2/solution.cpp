#include <bits/stdc++.h>
using namespace std;

// Function to balance two heaps
void balanceHeaps(priority_queue<int> &maxHeap, priority_queue<int, vector<int>, greater<int>> &minHeap) {
    if (maxHeap.size() > minHeap.size() + 1) {
        minHeap.push(maxHeap.top());
        maxHeap.pop();
    } else if (minHeap.size() > maxHeap.size()) {
        maxHeap.push(minHeap.top());
        minHeap.pop();
    }
}

// Function to get the median of the current window
int getMedian(priority_queue<int> &maxHeap, priority_queue<int, vector<int>, greater<int>> &minHeap) {
    if (maxHeap.size() == minHeap.size()) {
        return (maxHeap.top() + minHeap.top()) / 2;
    } else {
        return maxHeap.top();
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> a(N);
    for(int &x : a) cin >> x;

    priority_queue<int> maxHeap; // Max-heap for the lower half
    priority_queue<int, vector<int>, greater<int>> minHeap; // Min-heap for the upper half

    vector<int> medians;

    // Sliding window approach
    for(int i = 0; i < N; ++i){
        // Insert element into the appropriate heap
        if (maxHeap.empty() || maxHeap.top() >= a[i]) {
            maxHeap.push(a[i]);
        } else {
            minHeap.push(a[i]);
        }

        // Balance the heaps
        balanceHeaps(maxHeap, minHeap);

        // Collect medians for all subarrays ending at index i
        for(int j = i; j >= 0; --j){
            // Get the median of the current window
            int currentMedian = getMedian(maxHeap, minHeap);
            medians.push_back(currentMedian);

            // Remove the element at the start of the window
            if (maxHeap.top() == a[j]) {
                maxHeap.pop();
            } else {
                auto it = minHeap.find(a[j]);
                if (it != minHeap.end()) {
                    minHeap.erase(it);
                }
            }

            // Rebalance the heaps after removal
            balanceHeaps(maxHeap, minHeap);
        }
    }

    // Sort the medians to find the median of medians
    sort(medians.begin(), medians.end());

    // Find the median of the medians
    int result = medians[medians.size() / 2];

    cout << result << "\n";

    return 0;
}
