#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    int half = n / 2;
    string T = S.substr(0, half);

    // Calculate the effective range within T
    long long start = (l - 1) % half;
    long long end = (r - 1) % half;

    // Count occurrences of each letter in the effective range
    vector<int> count(26, 0);
    if (start <= end) {
        for (long long i = start; i <= end; ++i) {
            count[T[i] - 'a']++;
        }
    } else {
        for (long long i = start; i < half; ++i) {
            count[T[i] - 'a']++;
        }
        for (long long i = 0; i <= end; ++i) {
            count[T[i] - 'a']++;
        }
    }

    // Output the counts
    for (int i = 0; i < 26; ++i) {
        cout << count[i];
        if (i < 25) cout << " ";
    }
    cout << "\n";

    return 0;
}
