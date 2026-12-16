#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    string doubled_S = S + S;
    int period = 0;

    // Find the period of repetition
    for (int i = 1; i <= n; ++i) {
        if (doubled_S.substr(0, n) == doubled_S.substr(i, n)) {
            period = i;
            break;
        }
    }

    // If no period is found, the entire string repeats
    if (period == 0) {
        period = n;
    }

    // Calculate the effective range within one period
    long long start = (l - 1) % period;
    long long end = (r - 1) % period;
    long long full_periods = (r - l + 1) / period;
    long long extra_chars = (r - l + 1) % period;

    // Count occurrences in one period
    vector<int> count(26, 0);
    for (int i = 0; i < period; ++i) {
        count[doubled_S[i] - 'a']++;
    }

    // Calculate total occurrences
    vector<int> result(26, 0);
    for (int i = 0; i < 26; ++i) {
        result[i] = count[i] * full_periods;
    }

    // Add occurrences from the extra characters
    for (int i = 0; i < extra_chars; ++i) {
        result[doubled_S[start + i] - 'a']++;
    }

    // Output the result
    for (int i = 0; i < 26; ++i) {
        cout << result[i];
        if (i < 25) {
            cout << " ";
        }
    }
    cout << "\n";

    return 0;
}
