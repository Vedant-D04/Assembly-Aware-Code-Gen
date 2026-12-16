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

    // Sort the array to know the target positions
    vector<int> sorted_w = w;
    sort(sorted_w.begin(), sorted_w.end());

    // Calculate the minimum cost to sort the array
    int min_cost = 0;
    for (int i = 0; i < n; ++i) {
        if (w[i] != sorted_w[i]) {
            // Find the position of the element that should be at w[i]
            int j = i + 1;
            while (w[j] != sorted_w[i]) {
                ++j;
            }
            // Swap w[i] with w[j]
            min_cost += w[i] + w[j];
            swap(w[i], w[j]);
        }
    }

    cout << min_cost << endl;
    return 0;
}
