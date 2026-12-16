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
    for (int &x : a) {
        cin >> x;
    }

    vector<int> medians;
    for (int i = 0; i < N; ++i) {
        vector<int> subseq;
        for (int j = i; j < N; ++j) {
            subseq.push_back(a[j]);
            nth_element(subseq.begin(), subseq.begin() + (subseq.size() - 1) / 2, subseq.end());
            medians.push_back(subseq[(subseq.size() - 1) / 2]);
        }
    }

    nth_element(medians.begin(), medians.begin() + (medians.size() - 1) / 2, medians.end());
    cout << medians[(medians.size() - 1) / 2] << '\n';

    return 0;
}
