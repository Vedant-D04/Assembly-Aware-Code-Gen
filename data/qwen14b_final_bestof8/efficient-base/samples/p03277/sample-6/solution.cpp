#include <iostream>
#include <vector>
#include <set>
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

    // Multiset to keep track of medians
    multiset<int> medians;
    // Multiset to keep track of current subsequence
    multiset<int> current;

    for (int r = 0; r < N; ++r) {
        current.insert(a[r]);
        // Calculate median for the current subsequence
        auto it = current.begin();
        advance(it, current.size() / 2);
        medians.insert(*it);

        for (int l = 0; l <= r; ++l) {
            if (l == r) break;
            // Remove the leftmost element of the current subsequence
            current.erase(current.find(a[l]));
            // Recalculate median after removal
            if (current.size() > 0) {
                auto it = current.begin();
                advance(it, current.size() / 2);
                medians.insert(*it);
            }
        }
    }

    // Find the median of all medians
    auto it = medians.begin();
    advance(it, medians.size() / 2);
    cout << *it << '\n';

    return 0;
}
