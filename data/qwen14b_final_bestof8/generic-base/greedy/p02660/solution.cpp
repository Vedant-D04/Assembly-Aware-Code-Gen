#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;
    
    int count = 0;
    for (long long i = 2; i * i <= N; ++i) {
        if (N % i == 0) {
            ++count;
            while (N % i == 0) {
                N /= i;
            }
        }
    }
    if (N > 1) {
        ++count;
    }
    
    std::cout << count << std::endl;
    return 0;
}
