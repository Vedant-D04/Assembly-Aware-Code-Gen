#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, x;
    std::cin >> N >> x;
    
    std::vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }
    
    long long operations = 0;
    for (int i = 0; i < N - 1; ++i) {
        if (a[i] + a[i + 1] > x) {
            long long excess = a[i] + a[i + 1] - x;
            operations += excess;
            a[i + 1] -= excess;
            if (a[i + 1] < 0) {
                a[i] += a[i + 1];
                a[i + 1] = 0;
            }
        }
    }
    
    std::cout << operations << std::endl;
    return 0;
}
