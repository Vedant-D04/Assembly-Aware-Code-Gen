#include <cstdio>

const int MAX_LEN = 10;

int main() {
    char S[MAX_LEN + 1], T[MAX_LEN + 1], U[MAX_LEN + 1];
    int A, B;

    scanf("%s %s", S, T);
    scanf("%d %d", &A, &B);
    scanf("%s", U);

    int len = 0;
    while (S[len] && T[len] && U[len]) {
        if (S[len] != T[len] || S[len] != U[len] || T[len] != U[len]) break;
        len++;
    }

    int new_A = A, new_B = B;
    if (len > 0) {
        if (S[0] == U[0]) {
            new_A--;
        } else if (T[0] == U[0]) {
            new_B--;
        }
    }

    printf("%d %d\n", new_A, new_B);

    return 0;
}
