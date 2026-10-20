#include <iostream>
#include <string>

int main() {
    std::string S, T;
    std::cin >> S >> T;

    if (S == T) {
        std::cout << "Yes" << std::endl;
        return 0;
    }

    int n = S.length();
    for (int i = 0; i < n; ++i) {
        // Rotate S by one character
        char last = S[n - 1];
        for (int j = n - 1; j > 0; --j) {
            S[j] = S[j - 1];
        }
        S[0] = last;

        if (S == T) {
            std::cout << "Yes" << std::endl;
            return 0;
        }
    }

    std::cout << "No" << std::endl;
    return 0;
}
