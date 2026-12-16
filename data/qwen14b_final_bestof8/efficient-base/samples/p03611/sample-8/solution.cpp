#include <bits/stdc++.h>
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

    unordered_map<int, int> freq;
    for (int x : a) {
        ++freq[x];
    }

    int max_count = 0;
    for (const auto &[x, count] : freq) {
        max_count = max(max_count, count);
    }

    cout << max_count << '\n';

    return 0;
}
