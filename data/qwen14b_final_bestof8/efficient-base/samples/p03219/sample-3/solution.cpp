#include <cstdio>

int main() {
    int X, Y;
    std::scanf("%d %d", &X, &Y);
    int total_cost = X + Y / 2;
    std::printf("%d\n", total_cost);
    return 0;
}
