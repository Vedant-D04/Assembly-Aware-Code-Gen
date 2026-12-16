#include <iostream>
#include <vector>
#include <unordered_map>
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

    unordered_map<int, int> freq;
    for (int x : a) {
        freq[x]++;
    }

    int max_count = 0;
    for (const auto &[value, count] : freq) {
        int current_count = count;
        for (int i = 0; i < N; ++i) {
            if (abs(a[i] - value) <= 1) {
                current_count++;
            }
        }
        max_count = max(max_count, current_count);
    }

    cout << max_count << '\n';

    return 0;
}
