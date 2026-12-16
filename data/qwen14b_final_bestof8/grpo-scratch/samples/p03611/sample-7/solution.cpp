#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int &x : a) {
        cin >> x;
    }

    unordered_map<int, int> freq;
    for (int i = 0; i < N; ++i) {
        // Increment frequency for a[i]
        freq[a[i] + 1]++;
        // Decrement frequency for a[i]
        freq[a[i] - 1]++;
        // Do nothing for a[i]
        freq[a[i]]++;
    }

    int max_count = 0;
    for (const auto &pair : freq) {
        max_count = max(max_count, pair.second);
    }

    cout << max_count / 2 << endl;

    return 0;
}
