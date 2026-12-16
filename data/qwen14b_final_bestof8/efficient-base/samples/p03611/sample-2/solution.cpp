#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for (int &x : a) cin >> x;

    // Calculate the frequency of each number
    unordered_map<int, int> freq;
    for (int x : a) {
        freq[x]++;
    }

    // Calculate the maximum frequency after possible increments/decrements
    int max_count = 0;
    for (auto &[num, count] : freq) {
        // Check the current number
        max_count = max(max_count, count);

        // Check the number + 1
        if (freq.find(num + 1) != freq.end()) {
            max_count = max(max_count, count + freq[num + 1]);
        }

        // Check the number - 1
        if (freq.find(num - 1) != freq.end()) {
            max_count = max(max_count, count + freq[num - 1]);
        }
    }

    cout << max_count << '\n';
    return 0;
}
