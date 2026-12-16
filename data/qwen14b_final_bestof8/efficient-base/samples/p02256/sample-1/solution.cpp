#include <cstdio>

int main() {
    long long a, b;
    std::scanf("%lld %lld", &a, &b);
    
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    
    std::printf("%lld\n", a);
    return 0;
}
