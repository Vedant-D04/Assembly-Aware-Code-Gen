#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string S;
    long long l, r;
    std::cin >> S >> l >> r;

    int n = S.length();
    if (n % 2 != 0) {
        std::cerr << "Error: The input string is not even." << std::endl;
        return 1;
    }

    // Count occurrences of each character in the base string S
    std::vector<int> count(26, 0);
    for (char c : S) {
        count[c - 'a']++;
    }

    // Calculate the effective range within the base string
    long long base_length = n;
    long long start = (l - 1) % base_length;
    long long end = r % base_length;

    // If end is 0, it means it wraps around to the end of the base string
    if (end == 0) {
        end = base_length;
    }

    // Calculate the number of full repetitions
    long long full_repetitions_start = (l - 1) / base_length;
    long long full_repetitions_end = r / base_length;

    // Adjust the counts based on the effective range
    std::vector<long long> result(26, 0);
    for (int i = 0; i < 26; ++i) {
        result[i] = static_cast<long long>(count[i]) * (full_repetitions_end - full_repetitions_start);

        // Add the partial repetition at the start
        for (long long j = start; j < base_length; ++j) {
            if (S[j] - 'a' == i) {
                result[i]++;
            }
        }

        // Subtract the partial repetition at the end
        for (long long j = 0; j < end; ++j) {
            if (S[j] - 'a' == i) {
                result[i]--;
            }
        }
    }

    // Output the result
    for (int i = 0; i < 26; ++i) {
        if (i > 0) {
            std::cout << " ";
        }
        std::cout << result[i];
    }
    std::cout << std::endl;

    return 0;
}
