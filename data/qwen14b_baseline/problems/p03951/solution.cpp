#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    std::string s, t;
    std::cin >> s >> t;

    // Check if s and t are already the same
    if (s == t) {
        std::cout << N << std::endl;
        return 0;
    }

    // Find the longest suffix of s that matches the prefix of t
    int max_overlap = 0;
    for (int i = 1; i <= N; ++i) {
        if (s.substr(N - i) == t.substr(0, i)) {
            max_overlap = i;
        }
    }

    // The length of the shortest string is N + N - max_overlap
    std::cout << 2 * N - max_overlap << std::endl;

    return 0;
}
