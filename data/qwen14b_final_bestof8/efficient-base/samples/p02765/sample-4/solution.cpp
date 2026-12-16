#include <cstdio>

int main() {
    int N, R;
    std::scanf("%d %d", &N, &R);
    
    int innerRating = R;
    if (N < 10) {
        innerRating += 100 * (10 - N);
    }
    
    std::printf("%d\n", innerRating);
    return 0;
}
