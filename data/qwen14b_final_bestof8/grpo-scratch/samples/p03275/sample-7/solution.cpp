#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Create a multiset to store all medians
    multiset<int> medians;

    // Iterate over all possible subarrays
    for (int l = 0; l < N; ++l) {
        vector<int> subarray;
        for (int r = l; r < N; ++r) {
            subarray.push_back(a[r]);
            sort(subarray.begin(), subarray.end());
            int median = subarray[subarray.size() / 2];
            medians.insert(median);
        }
    }

    // Find the median of the medians
    auto it = medians.begin();
    advance(it, medians.size() / 2);
    cout << *it << endl;

    return 0;
}
