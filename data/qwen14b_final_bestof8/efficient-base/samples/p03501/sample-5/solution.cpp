#include <cstdio>

int main() {
    int N, A, B;
    scanf("%d %d %d", &N, &A, &B);
    printf("%d\n", std::min(N * A, B));
    return 0;
}
