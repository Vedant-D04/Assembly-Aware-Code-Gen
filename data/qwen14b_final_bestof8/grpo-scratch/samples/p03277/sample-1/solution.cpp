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
    for (int i = 0; i < N; ++i) {
        vector<int> subseq;
        for (int j = i; j < N; ++j) {
            subseq.push_back(a[j]);
            sort(subseq.begin(), subseq.end());
            int median = subseq[subseq.size() / 2];
            medians.push_back(median);
        }
    }

    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];

    cout << median_of_medians << endl;

    return 0;
}
