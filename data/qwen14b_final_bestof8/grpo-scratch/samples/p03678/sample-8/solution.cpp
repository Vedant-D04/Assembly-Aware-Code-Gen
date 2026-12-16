#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string S;
    long long l, r;
    std::cin >> S >> l >> r;

    // Ensure l and r are within bounds
    if (l > r) {
        std::cout << "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0" << std::endl;
        return 0;
    }

    // Calculate the length of S
    long long len = S.length();

    // Adjust l and r to be within the bounds of S
    if (l > len || r < 1) {
        std::cout << "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0" << std::endl;
        return 0;
    }

    // Ensure l and r are within the bounds of S
    l = std::max(l - 1, 0LL);
    r = std::min(r - 1, len - 1);

    // Count occurrences of each letter from l to r
    std::vector<int> count(26, 0);
    for (long long i = l; i <= r; ++i) {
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
