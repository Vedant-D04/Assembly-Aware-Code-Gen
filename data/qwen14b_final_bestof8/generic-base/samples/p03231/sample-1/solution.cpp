#include <iostream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Compute the least common multiple (LCM) of N and M
    long long lcm = (N * M) / gcd(N, M);

    // Check if we can construct the good string
    vector<int> freq_S(26, 0), freq_T(26, 0);
    for (char c : S) freq_S[c - 'a']++;
    for (char c : T) freq_T[c - 'a']++;

    for (int i = 0; i < 26; ++i) {
        if (freq_S[i] * (lcm / N) != freq_T[i] * (lcm / M)) {
            cout << -1 << endl;
            return 0;
        }
    }

    cout << lcm << endl;
    return 0;
}
