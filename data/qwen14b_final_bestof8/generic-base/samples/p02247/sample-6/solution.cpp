#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    int m = T.size(), n = P.size();
    for (int i = 0; i <= m - n; ++i) {
        bool match = true;
        for (int j = 0; j < n; ++j) {
            if (T[i + j] != P[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            std::cout << i << '\n';
        }
    }

    return 0;
}
