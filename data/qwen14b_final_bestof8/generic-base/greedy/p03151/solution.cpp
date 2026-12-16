#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<long long> A(N), B(N);
    for(auto &x : A) std::cin >> x;
    for(auto &x : B) std::cin >> x;
    
    long long sumA = 0, sumB = 0;
    for(int i = 0; i < N; ++i) {
        sumA += A[i];
        sumB += B[i];
    }
    
    if(sumA < sumB) {
        std::cout << -1 << '\n';
        return 0;
    }
    
    std::vector<long long> diff(N);
    for(int i = 0; i < N; ++i) {
        diff[i] = A[i] - B[i];
    }
    
    std::sort(diff.begin(), diff.end(), std::greater<long long>());
    
    long long currentSum = 0;
    int changes = 0;
    for(int i = 0; i < N; ++i) {
        currentSum += diff[i];
        ++changes;
        if(currentSum >= sumA - sumB) {
            break;
        }
    }
    
    if(currentSum < sumA - sumB) {
        std::cout << -1 << '\n';
    } else {
        std::cout << changes << '\n';
    }
    
    return 0;
}
