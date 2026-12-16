#include <bits/stdc++.h>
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

    // Multiset to store all medians
    multiset<int> medians;

    // Function to add a median to the multiset
    auto add_median = [&](int l, int r) {
        vector<int> subseq(a.begin() + l, a.begin() + r + 1);
        sort(subseq.begin(), subseq.end());
        int median = subseq[(r - l) / 2];
        medians.insert(median);
    };

    // Add all subsequence medians
    for (int l = 0; l < N; ++l) {
        for (int r = l; r < N; ++r) {
            add_median(l, r);
        }
    }

    // Find the median of all medians
    int total_size = medians.size();
    auto it = medians.begin();
    advance(it, total_size / 2);
    cout << *it << '\n';

    return 0;
}
