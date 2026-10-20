#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    int n = T.length();
    int m = P.length();

    for (int i = 0; i <= n - m; ++i) {
        bool match = true;
        for (int j = 0; j < m; ++j) {
            if (T[i + j] != P[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            std::cout << i << std::endl;
        }
    }

    return 0;
}
