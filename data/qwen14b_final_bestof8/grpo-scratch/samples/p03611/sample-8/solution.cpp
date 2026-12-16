#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Create a frequency map for the original array
    unordered_map<int, int> freq;
    for (int x : a) {
        freq[x]++;
    }

    // Create a frequency map for the modified array
    unordered_map<int, int> freq_mod;
    for (int x : a) {
        freq_mod[x + 1]++;
        freq_mod[x - 1]++;
        freq_mod[x]++;
    }

    // Find the maximum frequency in the modified array
    int max_count = 0;
    for (const auto& [key, value] : freq_mod) {
        max_count = max(max_count, value);
    }

    cout << max_count << endl;
    return 0;
}
