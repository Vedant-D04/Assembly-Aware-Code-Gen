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
    for (int len = 1; len <= N; ++len) {
        for (int l = 0; l + len <= N; ++l) {
            vector<int> subseq(a.begin() + l, a.begin() + l + len);
            nth_element(subseq.begin(), subseq.begin() + subseq.size() / 2, subseq.end());
            medians.push_back(subseq[subseq.size() / 2]);
        }
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << endl;

    return 0;
}
