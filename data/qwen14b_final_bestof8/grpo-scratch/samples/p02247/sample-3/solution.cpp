#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    int n = T.length();
    int m = P.length();

    for (int i = 0; i <= n - m; ++i) {
        bool found = true;
        for (int j = 0; j < m; ++j) {
            if (T[i + j] != P[j]) {
                found = false;
                break;
            }
        }
        if (found) {
            std::cout << i << std::endl;
        }
    }

    return 0;
}
