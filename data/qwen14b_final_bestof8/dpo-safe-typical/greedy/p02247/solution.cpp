#include <iostream>
#include <cstring>

int main() {
    char T[1001], P[1001];
    std::cin >> T >> P;
    int lenT = std::strlen(T);
    int lenP = std::strlen(P);

    if (lenT < lenP) return 0;

    const char* t = T;
    const char* p = P;

    for (int i = 0; i <= lenT - lenP; ++i) {
        bool isMatch = true;
        for (int j = 0; j < lenP; ++j) {
            if (t[i + j] != p[j]) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) std::cout << i << '\n';
    }

    return 0;
}
