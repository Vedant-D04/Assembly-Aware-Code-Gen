#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(3 * N);
    for (int i = 0; i < 3 * N; ++i) {
        cin >> a[i];
    }

    // Max heap to keep track of the largest elements
    priority_queue<int> max_heap;
    // Min heap to keep track of the smallest elements
    priority_queue<int, vector<int>, greater<int>> min_heap;

    long long sum_first_half = 0;
    long long sum_second_half = 0;

    // First, we add the first N elements to the max heap and calculate their sum
    for (int i = 0; i < N; ++i) {
        max_heap.push(a[i]);
        sum_first_half += a[i];
    }

    // Then, we add the next N elements to the min heap and calculate their sum
    for (int i = N; i < 2 * N; ++i) {
        min_heap.push(a[i]);
        sum_second_half += a[i];
    }

    // Now, we process the last N elements
    for (int i = 2 * N; i < 3 * N; ++i) {
        int current = a[i];

        // If the current element is larger than the smallest element in the second half,
        // we can potentially increase the score by replacing the smallest element with the current one.
        if (!min_heap.empty() && current > min_heap.top()) {
            sum_second_half -= min_heap.top();
            sum_second_half += current;
            min_heap.pop();
            min_heap.push(current);
        }
    }

    // The maximum possible score is the difference between the sums of the two halves
    cout << sum_first_half - sum_second_half << endl;

    return 0;
}
