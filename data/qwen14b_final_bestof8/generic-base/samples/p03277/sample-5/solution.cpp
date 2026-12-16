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
        for (int start = 0; start + len - 1 < N; ++start) {
            int end = start + len - 1;
            vector<int> subseq(a.begin() + start, a.begin() + end + 1);
            nth_element(subseq.begin(), subseq.begin() + subseq.size() / 2, subseq.end());
            medians.push_back(subseq[subseq.size() / 2]);
        }
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << endl;

    return 0;
}
