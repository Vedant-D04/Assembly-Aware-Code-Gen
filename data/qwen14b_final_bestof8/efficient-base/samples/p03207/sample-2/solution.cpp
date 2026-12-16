#include <cstdio>
#include <algorithm>

int main() {
    int N;
    scanf("%d", &N);
    
    int max_price = 0;
    long long total = 0;
    
    for (int i = 0; i < N; ++i) {
        int price;
        scanf("%d", &price);
        total += price;
        if (price > max_price) {
            max_price = price;
        }
    }
    
    total -= max_price / 2;
    
    printf("%lld\n", total);
    
    return 0;
}
