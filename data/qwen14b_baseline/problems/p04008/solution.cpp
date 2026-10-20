#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Create a map to store the frequency of each teleporter destination
    unordered_map<int, int> freq;
    for (int i = 0; i < N; ++i) {
        freq[a[i]]++;
    }

    // Find the maximum frequency of any teleporter destination
    int max_freq = 0;
    for (const auto& p : freq) {
        max_freq = max(max_freq, p.second);
    }

    // The minimum number of teleporters to change is N - max_freq * (K / gcd(K, N))
    int gcd_value = __gcd(K, N);
    int result = N - max_freq * (K / gcd_value);

    cout << result << endl;

    return 0;
}
