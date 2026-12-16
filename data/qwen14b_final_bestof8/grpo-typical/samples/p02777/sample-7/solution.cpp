#include <cstdio>
#include <cstring>

int main() {
    char S[11], T[11], U[11];
    int A, B;

    scanf("%s %s", S, T);
    scanf("%d %d", &A, &B);
    scanf("%s", U);

    if (strcmp(S, U) == 0) {
        printf("%d %d\n", A - 1, B);
    } else {
        printf("%d %d\n", A, B - 1);
    }

    return 0;
}
