#include <cstdio>
#include <algorithm>

int main() {
    int N;
    std::scanf("%d", &N);
    
    int max_price = 0;
    int total = 0;
    
    for(int i = 0; i < N; ++i) {
        int price;
        std::scanf("%d", &price);
        total += price;
        if(price > max_price) {
            max_price = price;
        }
    }
    
    total -= max_price / 2;
    
    std::printf("%d\n", total);
    
    return 0;
}
