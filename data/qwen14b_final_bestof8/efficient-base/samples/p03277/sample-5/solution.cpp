#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    vector<int> medians;
    for (int l = 0; l < N; ++l) {
        vector<int> subseq;
        for (int r = l; r < N; ++r) {
            subseq.push_back(a[r]);
            nth_element(subseq.begin(), subseq.begin() + subseq.size() / 2, subseq.end());
            medians.push_back(subseq[subseq.size() / 2]);
        }
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << '\n';

    return 0;
}
