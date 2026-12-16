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
    unordered_map<int, int> freq;

    // Read the input sequence
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
        ++freq[a[i]];
    }

    // Calculate the frequency of all possible values after operations
    unordered_map<int, int> new_freq;
    for (const auto& [value, count] : freq) {
        ++new_freq[value - 1];
        ++new_freq[value];
        ++new_freq[value + 1];
    }

    // Find the maximum frequency
    int max_count = 0;
    for (const auto& [_, count] : new_freq) {
        if (count > max_count) {
            max_count = count;
        }
    }

    cout << max_count << '\n';
    return 0;
}
