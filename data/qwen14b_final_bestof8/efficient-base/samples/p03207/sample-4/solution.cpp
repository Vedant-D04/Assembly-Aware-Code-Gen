#include <cstdio>
#include <algorithm>

int main() {
    int N;
    std::scanf("%d", &N);
    
    int prices[10];
    for(int i = 0; i < N; ++i) {
        std::scanf("%d", &prices[i]);
    }
    
    std::sort(prices, prices + N);
    
    int total = 0;
    for(int i = 0; i < N; ++i) {
        if(i == N - 1) {
            total += prices[i] / 2;
        } else {
            total += prices[i];
        }
    }
    
    std::printf("%d\n", total);
    return 0;
}
