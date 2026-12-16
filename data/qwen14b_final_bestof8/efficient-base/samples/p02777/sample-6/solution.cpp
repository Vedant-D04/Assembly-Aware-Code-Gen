#include <cstdio>
#include <cstring>

int main() {
    char S[11], T[11], U[11];
    int A, B;

    // Fast input
    scanf("%s %s", S, T);
    scanf("%d %d", &A, &B);
    scanf("%s", U);

    // Check if U matches S or T and decrement the corresponding counter
    if (strcmp(S, U) == 0) {
        --A;
    } else if (strcmp(T, U) == 0) {
        --B;
    }

    // Output the result
    printf("%d %d\n", A, B);

    return 0;
}
