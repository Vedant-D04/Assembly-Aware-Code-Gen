#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string S;
    long long l, r;
    std::cin >> S >> l >> r;

    int n = S.size();
    std::string T = S + S;
    int period = n;

    // Find the smallest period of the string T
    for (int i = 1; i <= n; ++i) {
        if (T.substr(0, n) == T.substr(i, n)) {
            period = i;
            break;
        }
    }

    // Calculate the effective range in the repeating pattern
    long long start = (l - 1) % period;
    long long end = (r - 1) % period;

    // Count occurrences in the repeating pattern
    std::vector<int> count(26, 0);
    for (int i = 0; i < period; ++i) {
        count[S[i] - 'a']++;
    }

    // Calculate the number of full periods in the range
    long long full_periods = (r - l + 1) / period;
    long long extra_chars = (r - l + 1) % period;

    // Adjust the count based on the number of full periods
    for (int i = 0; i < 26; ++i) {
        count[i] *= full_periods;
    }

    // Add the count for the extra characters
    for (int i = start; i <= end; ++i) {
        count[S[i] - 'a']++;
    }

    // Output the counts
    for (int i = 0; i < 26; ++i) {
        std::cout << count[i];
        if (i < 25) std::cout << " ";
    }
    std::cout << std::endl;

    return 0;
}
