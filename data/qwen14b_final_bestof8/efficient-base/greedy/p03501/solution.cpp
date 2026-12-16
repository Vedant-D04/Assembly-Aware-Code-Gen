#include <cstdio>

int main() {
    int N, A, B;
    std::scanf("%d %d %d", &N, &A, &B);
    int plan1 = A * N;
    int plan2 = B;
    std::printf("%d\n", plan1 < plan2 ? plan1 : plan2);
    return 0;
}
