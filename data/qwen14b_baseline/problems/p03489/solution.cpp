#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    unordered_map<int, int> freq;

    // Read the input sequence
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
        freq[a[i]]++;
    }

    // Calculate the minimum number of removals needed
    int removals = 0;
    for (const auto& [value, count] : freq) {
        if (count > value) {
            removals += count - value;
        }
    }

    cout << removals << endl;
    return 0;
}
