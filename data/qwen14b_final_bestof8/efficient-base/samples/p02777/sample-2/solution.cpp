#include <iostream>
#include <cstdio>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    char S[11], T[11], U[11];
    int A, B;

    std::scanf("%s %s", S, T);
    std::scanf("%d %d", &A, &B);
    std::scanf("%s", U);

    if (std::strcmp(S, U) == 0) {
        --A;
    } else {
        --B;
    }

    std::printf("%d %d\n", A, B);

    return 0;
}
