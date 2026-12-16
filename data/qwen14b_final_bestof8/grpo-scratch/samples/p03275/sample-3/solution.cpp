#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Multiset to store all medians
    multiset<int> all_medians;

    // Iterate over all possible starting points
    for (int l = 0; l < N; ++l) {
        // Multiset to store the current subsequence
        multiset<int> current_subseq;
        for (int r = l; r < N; ++r) {
            // Add the current element to the subsequence
            current_subseq.insert(a[r]);

            // Compute the median of the current subsequence
            int size = r - l + 1;
            auto it = current_subseq.begin();
            advance(it, size / 2);
            int median = *it;

            // Insert the median into the set of all medians
            all_medians.insert(median);
        }
    }

    // Find the median of all medians
    int total_medians = N * (N + 1) / 2;
    auto it = all_medians.begin();
    advance(it, total_medians / 2);
    cout << *it << endl;

    return 0;
}
