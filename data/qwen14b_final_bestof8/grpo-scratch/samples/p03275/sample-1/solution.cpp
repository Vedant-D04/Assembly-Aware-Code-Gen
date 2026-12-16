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
    for (int l = 0; l < N; ++l) {
        vector<int> current_subseq;
        for (int r = l; r < N; ++r) {
            current_subseq.push_back(a[r]);
            sort(current_subseq.begin(), current_subseq.end());
            medians.push_back(current_subseq[current_subseq.size() / 2]);
        }
    }

    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];
    cout << median_of_medians << endl;

    return 0;
}
