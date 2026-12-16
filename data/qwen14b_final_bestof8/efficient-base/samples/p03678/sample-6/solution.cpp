#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    long long len = (r - l + 1);

    // Calculate the effective range within S
    long long start = (l - 1) % n;
    long long end = (r - 1) % n;

    // Count occurrences in the effective range
    int count[26] = {0};
    if (start <= end) {
        for (long long i = start; i <= end; ++i) {
            count[S[i] - 'a']++;
        }
    } else {
        for (long long i = start; i < n; ++i) {
            count[S[i] - 'a']++;
        }
        for (long long i = 0; i <= end; ++i) {
            count[S[i] - 'a']++;
        }
    }

    // Scale the counts based on the number of full repetitions
    long long full_repetitions = len / n;
    for (int i = 0; i < 26; ++i) {
        count[i] *= full_repetitions;
    }

    // Add the remaining part if there is any
    long long remaining = len % n;
    for (long long i = 0; i < remaining; ++i) {
        count[S[i] - 'a']++;
    }

    // Output the counts
    for (int i = 0; i < 26; ++i) {
        cout << count[i] << (i < 25 ? ' ' : '\n');
    }

    return 0;
}
