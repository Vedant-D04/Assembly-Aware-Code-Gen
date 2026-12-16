#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to find the median of a sorted array
int findMedian(vector<int>& arr) {
    int n = arr.size();
    return arr[n / 2];
}

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    vector<int> medians;
    // Iterate over all possible starting points of subsequences
    for (int l = 0; l < N; ++l) {
        vector<int> subseq;
        // Iterate over all possible ending points of subsequences
        for (int r = l; r < N; ++r) {
            subseq.push_back(a[r]);
            // Sort the current subsequence
            sort(subseq.begin(), subseq.end());
            // Find the median of the current subsequence and add it to the medians list
            medians.push_back(findMedian(subseq));
        }
    }

    // Sort the list of medians
    sort(medians.begin(), medians.end());

    // Find the median of the medians list
    int result = findMedian(medians);

    // Output the result
    cout << result << endl;

    return 0;
}
