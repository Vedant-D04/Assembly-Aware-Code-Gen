#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    long long N, K;
    cin >> N >> K;
    
    vector<long long> A(N);
    for(auto &a : A) cin >> a;
    
    unordered_map<long long, long long> prefix_count;
    prefix_count[0] = 1; // To handle subarrays starting from index 0
    
    long long current_sum = 0;
    long long count = 0;
    
    for(long long i = 0; i < N; ++i) {
        current_sum += A[i];
        long long target = (current_sum % K + K) % K;
        
        if(prefix_count.find(target) != prefix_count.end()) {
            count += prefix_count[target];
        }
        
        prefix_count[(current_sum % K + K) % K]++;
    }
    
    cout << count << endl;
    
    return 0;
}
