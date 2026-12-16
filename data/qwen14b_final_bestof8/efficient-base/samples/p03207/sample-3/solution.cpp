#include <cstdio>
#include <algorithm>

int main() {
    int N;
    scanf("%d", &N);
    
    int prices[10];
    for(int i = 0; i < N; ++i) {
        scanf("%d", &prices[i]);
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
    
    printf("%d\n", total);
    
    return 0;
}
