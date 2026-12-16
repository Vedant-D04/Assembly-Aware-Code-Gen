#include <iostream>
#include <string>

int main() {
    char S[11], T[11], U[11];
    int A, B;

    std::cin >> S >> T;
    std::cin >> A >> B;
    std::cin >> U;

    int S_count = A, T_count = B;

    if (strcmp(S, U) == 0) {
        S_count--;
    } else {
        T_count--;
    }

    std::cout << S_count << " " << T_count << std::endl;

    return 0;
}
