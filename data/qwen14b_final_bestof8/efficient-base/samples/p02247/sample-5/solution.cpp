#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string T, P;
    std::getline(std::cin, T);
    std::getline(std::cin, P);

    int n = T.size();
    int m = P.size();

    for (int i = 0; i <= n - m; ++i) {
        bool match = true;
        for (int j = 0; j < m; ++j) {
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
