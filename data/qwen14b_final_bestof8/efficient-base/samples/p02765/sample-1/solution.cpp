#include <cstdio>

int main() {
    int N, R;
    std::scanf("%d %d", &N, &R);
    
    int inner_rating;
    if (N >= 10) {
        inner_rating = R;
    } else {
        inner_rating = R + 100 * (10 - N);
    }
    
    std::printf("%d\n", inner_rating);
    return 0;
}
