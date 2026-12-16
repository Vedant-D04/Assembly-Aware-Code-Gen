#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    string T = S.substr(0, n / 2);

    // Calculate the effective positions in S and T
    long long pos_l = (l - 1) % n;
    long long pos_r = (r - 1) % n;

    // If pos_l is in T, adjust it to be in S
    if (pos_l >= n / 2) {
        pos_l -= n / 2;
    }
    if (pos_r >= n / 2) {
        pos_r -= n / 2;
    }

    // Count occurrences in S
    vector<int> count_S(26, 0);
    for (int i = pos_l; i <= pos_r; ++i) {
        count_S[S[i] - 'a']++;
    }

    // Count occurrences in T
    vector<int> count_T(26, 0);
    for (char c : T) {
        count_T[c - 'a']++;
    }

    // Calculate the number of full T segments in the range
    long long full_T_count = (r - l + 1) / n;
    long long remaining_length = (r - l + 1) % n;

    // Adjust the range for the remaining part
    if (remaining_length > 0) {
        pos_l = 0;
        pos_r = remaining_length - 1;
    }

    // Count occurrences in the remaining part of T
    vector<int> count_remaining_T(26, 0);
    for (int i = pos_l; i <= pos_r; ++i) {
        count_remaining_T[T[i] - 'a']++;
    }

    // Combine counts
    vector<int> result(26, 0);
    for (int i = 0; i < 26; ++i) {
        result[i] = count_S[i] + full_T_count * count_T[i] + count_remaining_T[i];
    }

    // Output the result
    for (int i = 0; i < 26; ++i) {
        cout << result[i] << (i == 25 ? '\n' : ' ');
    }

    return 0;
}
