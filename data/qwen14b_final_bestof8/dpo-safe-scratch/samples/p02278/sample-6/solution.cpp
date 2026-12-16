#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }

    // Create a copy of the array and sort it to determine the correct positions
    vector<int> sorted_w = w;
    sort(sorted_w.begin(), sorted_w.end());

    // Initialize the cost
    long long cost = 0;

    // Use a priority queue to keep track of the smallest elements
    // We will use a min-heap to always get the smallest element quickly
    priority_queue<int, vector<int>, greater<int>> pq(w.begin(), w.end());

    // Iterate over the sorted array and find the minimum cost to move elements to their correct positions
    for (int i = 0; i < n; ++i) {
        if (w[i] != sorted_w[i]) {
            // Find the smallest element in the remaining unsorted part
            int smallest = pq.top();
            pq.pop();

            // Swap the smallest element with the current element
            cost += w[i] + smallest;
            w[i] = smallest;
        } else {
            // If the element is already in the correct position, remove it from the heap
            pq.pop();
        }
    }

    cout << cost << endl;

    return 0;
}
