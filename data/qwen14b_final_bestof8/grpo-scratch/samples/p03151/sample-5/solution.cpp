#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<long long> A(N), B(N);
    for(int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    for(int i = 0; i < N; ++i) {
        std::cin >> B[i];
    }
    
    long long totalReadiness = 0;
    long long requiredReadiness = 0;
    
    std::vector<int> differences;
    
    for(int i = 0; i < N; ++i) {
        totalReadiness += A[i];
        requiredReadiness += B[i];
        
        if(A[i] > B[i]) {
            differences.push_back(A[i] - B[i]);
        }
    }
    
    if(totalReadiness < requiredReadiness) {
        std::cout << -1 << std::endl;
        return 0;
    }
    
    std::sort(differences.begin(), differences.end(), std::greater<int>());
    
    long long extraReadiness = totalReadiness - requiredReadiness;
    int changes = 0;
    
    for(int diff : differences) {
        if(extraReadiness >= diff) {
            extraReadiness -= diff;
            ++changes;
        } else {
            break;
        }
    }
    
    std::cout << changes << std::endl;
    
    return 0;
}
