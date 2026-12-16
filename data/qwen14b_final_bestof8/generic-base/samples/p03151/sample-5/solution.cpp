#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<long long> A(N), B(N);
    for(int i = 0; i < N; ++i){
        std::cin >> A[i];
    }
    for(int i = 0; i < N; ++i){
        std::cin >> B[i];
    }
    
    long long sumA = 0, sumB = 0;
    for(int i = 0; i < N; ++i){
        sumA += A[i];
        sumB += B[i];
    }
    
    if(sumA < sumB){
        std::cout << "-1\n";
        return 0;
    }
    
    std::vector<long long> diff(N);
    for(int i = 0; i < N; ++i){
        diff[i] = A[i] - B[i];
    }
    
    std::sort(diff.rbegin(), diff.rend());
    
    long long extra = sumA - sumB;
    int changes = 0;
    
    for(int i = 0; i < N; ++i){
        if(extra <= 0){
            break;
        }
        if(diff[i] > 0){
            long long use = std::min(diff[i], extra);
            extra -= use;
            changes++;
        }
    }
    
    if(extra > 0){
        std::cout << "-1\n";
    } else {
        std::cout << changes << "\n";
    }
    
    return 0;
}
