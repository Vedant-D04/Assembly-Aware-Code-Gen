#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    long long len = r - l + 1;

    // Calculate the effective range within one period of S
    long long start = (l - 1) % n;
    long long end = (r - 1) % n;

    vector<int> freq(26, 0);

    // If the interval is within one period
    if (start <= end) {
        for (long long i = start; i <= end; ++i) {
            freq[S[i] - 'a']++;
        }
    } else {
        // If the interval wraps around the end of the period
        for (long long i = start; i < n; ++i) {
            freq[S[i] - 'a']++;
        }
        for (long long i = 0; i <= end; ++i) {
            freq[S[i] - 'a']++;
        }
    }

    // Scale the frequencies based on the number of full periods
    long long full_periods = len / n;
    for (int i = 0; i < 26; ++i) {
        freq[i] *= full_periods;
    }

    // Add the remaining characters from the partial period
    if (len % n != 0) {
        for (long long i = 0; i < len % n; ++i) {
            freq[S[i] - 'a']++;
        }
    }

    // Output the frequencies
    for (int i = 0; i < 26; ++i) {
        cout << freq[i] << (i < 25 ? " " : "\n");
    }

    return 0;
}
