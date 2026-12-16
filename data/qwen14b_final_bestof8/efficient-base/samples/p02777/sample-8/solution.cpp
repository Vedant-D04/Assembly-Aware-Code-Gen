#include <cstdio>
#include <cstring>

int main() {
    char S[11], T[11], U[11];
    int A, B;

    // Fast input
    scanf("%s %s", S, T);
    scanf("%d %d", &A, &B);
    scanf("%s", U);

    // Check which ball was thrown away and update counts
    if (strcmp(S, U) == 0) {
        A--;
    } else if (strcmp(T, U) == 0) {
        B--;
    }

    // Fast output
    printf("%d %d\n", A, B);

    return 0;
}
