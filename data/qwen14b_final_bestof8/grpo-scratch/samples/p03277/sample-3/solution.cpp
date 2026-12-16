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

    // Calculate all medians of subsequences
    vector<int> medians;
    for (int l = 0; l < N; ++l) {
        vector<int> subseq;
        for (int r = l; r < N; ++r) {
            subseq.push_back(a[r]);
            sort(subseq.begin(), subseq.end());
            medians.push_back(subseq[subseq.size() / 2]);
        }
    }

    // Find the median of the medians
    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];

    cout << median_of_medians << endl;

    return 0;
}
