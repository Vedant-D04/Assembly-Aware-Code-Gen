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

    // Calculate medians of all subarrays
    vector<int> medians;
    for (int l = 0; l < N; ++l) {
        vector<int> subarray;
        for (int r = l; r < N; ++r) {
            subarray.push_back(a[r]);
            sort(subarray.begin(), subarray.end());
            int size = subarray.size();
            medians.push_back(subarray[size / 2]);
        }
    }

    // Find the median of the medians
    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];

    cout << median_of_medians << endl;

    return 0;
}
