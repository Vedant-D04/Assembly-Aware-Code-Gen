#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    string doubled_S = S + S;

    // Find the smallest k such that doubled_S[:2n+k] is even
    int k = 0;
    while (doubled_S.substr(0, n + k) != doubled_S.substr(n, n + k)) {
        ++k;
    }

    // The period of the repeating string
    int period = n + k;

    // Count the occurrences of each character in one period
    vector<int> count(26, 0);
    for (char c : doubled_S.substr(0, period)) {
        count[c - 'a']++;
    }

    // Calculate the number of full periods in the range [l, r]
    long long start_period = (l - 1) / period;
    long long end_period = r / period;

    // Calculate the number of characters in the partial periods
    long long start_partial = (l - 1) % period;
    long long end_partial = r % period;

    // Initialize the result vector
    vector<long long> result(26, 0);

    // Add the contributions from the full periods
    for (int i = 0; i < 26; ++i) {
        result[i] = count[i] * (end_period - start_period);
    }

    // Add the contributions from the start partial period
    for (long long i = start_partial; i < period; ++i) {
        if (doubled_S[i] == 'a' + 25) {
            result[25]++;
        } else {
            result[doubled_S[i] - 'a']++;
        }
    }

    // Subtract the contributions from the end partial period
    if (end_period > start_period) {
        for (long long i = 0; i < end_partial; ++i) {
            if (doubled_S[i] == 'a' + 25) {
                result[25]--;
            } else {
                result[doubled_S[i] - 'a']--;
            }
        }
    }

    // Output the result
    for (int i = 0; i < 26; ++i) {
        cout << result[i] << " ";
    }
    cout << endl;

    return 0;
}
