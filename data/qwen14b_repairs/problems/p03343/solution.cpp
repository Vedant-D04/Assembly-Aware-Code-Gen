#include <climits>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N, K, Q;
    cin >> N >> K >> Q;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Min-heap to keep track of the smallest elements in the current window
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> min_heap;
    // Max-heap to keep track of the largest elements in the current window
    priority_queue<pair<int, int>> max_heap;

    // Initialize the heaps with the first K elements
    for (int i = 0; i < K; ++i) {
        min_heap.emplace(A[i], i);
        max_heap.emplace(A[i], i);
    }

    int X = INT_MIN, Y = INT_MAX;

    // Perform Q operations
    for (int q = 0; q < Q; ++q) {
        // The smallest element in the current window
        Y = min(Y, min_heap.top().first);
        // Remove the smallest element from the window
        min_heap.pop();
        max_heap.pop();

        // If we are not at the last window, add the next element to the window
        if (q < Q - 1) {
            int next_index = q + K;
            min_heap.emplace(A[next_index], next_index);
            max_heap.emplace(A[next_index], next_index);
        }
    }

    // The largest element removed in the Q operations
    X = max_heap.top().first;

    cout << X - Y << endl;

    return 0;
}
