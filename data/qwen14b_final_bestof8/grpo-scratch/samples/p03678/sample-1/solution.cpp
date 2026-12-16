#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    // Since S is even, we can split it into two equal halves A and B
    string A = S.substr(0, n / 2);
    string B = S.substr(n / 2);

    // Calculate the stabilized pattern
    string pattern = A + B;
    int pattern_length = pattern.length();

    // Count occurrences of each character in the pattern
    vector<int> count(26, 0);
    for (char c : pattern) {
        count[c - 'a']++;
    }

    // Calculate the number of full patterns in the range [l, r]
    long long start_index = l - 1; // Convert to zero-based index
    long long end_index = r - 1;   // Convert to zero-based index

    long long full_patterns_start = start_index / pattern_length;
    long long full_patterns_end = end_index / pattern_length;

    // Calculate the number of characters in the partial patterns
    long long partial_start = start_index % pattern_length;
    long long partial_end = end_index % pattern_length;

    // If partial_start is greater than partial_end, we need to handle it separately
    if (partial_start > partial_end) {
        full_patterns_end--; // Adjust for the partial overlap
        partial_end += pattern_length;
    }

    // Calculate the total count of characters in the full patterns
    for (int i = 0; i < 26; ++i) {
        count[i] *= (full_patterns_end - full_patterns_start);
    }

    // Add the counts from the partial patterns
    for (long long i = partial_start; i <= partial_end; ++i) {
        count[pattern[i] - 'a']++;
    }

    // Output the result
    for (int i = 0; i < 26; ++i) {
        cout << count[i];
        if (i < 25) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}
