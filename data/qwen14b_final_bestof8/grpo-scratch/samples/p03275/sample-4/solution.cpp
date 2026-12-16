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

    vector<int> medians;
    // Generate all possible contiguous subsequences
    for (int l = 0; l < N; ++l) {
        vector<int> subseq;
        for (int r = l; r < N; ++r) {
            subseq.push_back(a[r]);
            sort(subseq.begin(), subseq.end());
            int median = subseq[subseq.size() / 2];
            medians.push_back(median);
        }
    }

    // Sort the medians to find the median of medians
    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];

    cout << median_of_medians << endl;

    return 0;
}
