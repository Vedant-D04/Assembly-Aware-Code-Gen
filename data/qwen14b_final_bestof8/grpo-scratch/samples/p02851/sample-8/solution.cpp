#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    long long N, K;
    std::cin >> N >> K;
    
    std::vector<long long> A(N);
    for(auto &a : A){
        std::cin >> a;
    }
    
    std::unordered_map<long long, long long> prefix_count;
    prefix_count[0] = 1;
    
    long long current_sum = 0;
    long long count = 0;
    
    for(long long i = 0; i < N; ++i){
        current_sum += A[i];
        long long target = (current_sum % K + K) % K;
        long long need = (target - (i + 1) + K) % K;
        
        if(prefix_count.find(need) != prefix_count.end()){
            count += prefix_count[need];
        }
        
        prefix_count[target]++;
    }
    
    std::cout << count << std::endl;
    
    return 0;
}
