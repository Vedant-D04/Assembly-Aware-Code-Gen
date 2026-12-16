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

    // Create a sorted copy of the array
    vector<int> sorted_w = w;
    sort(sorted_w.begin(), sorted_w.end());

    // Create a mapping from value to its index in the sorted array
    vector<int> index_map(10001, -1); // Since 0 <= w_i <= 10^4
    for (int i = 0; i < n; ++i) {
        index_map[sorted_w[i]] = i;
    }

    long long total_cost = 0;

    // Iterate over the array and make swaps to sort it
    for (int i = 0; i < n; ++i) {
        if (w[i] != sorted_w[i]) {
            // Find the smallest element that needs to be swapped
            int min_value = 10001;
            int min_index = -1;
            for (int j = i; j < n; ++j) {
                if (index_map[w[j]] < index_map[w[i]] && w[j] < min_value) {
                    min_value = w[j];
                    min_index = j;
                }
            }

            // Swap the found element with the current element
            swap(w[i], w[min_index]);
            // Update the cost
            total_cost += w[i] + w[min_index];
        }
    }

    cout << total_cost << endl;

    return 0;
}
