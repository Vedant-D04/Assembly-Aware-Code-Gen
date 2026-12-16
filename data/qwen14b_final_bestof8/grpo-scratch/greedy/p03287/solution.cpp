#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    long long N, M;
    cin >> N >> M;
    
    vector<long long> A(N);
    for(long long i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    unordered_map<long long, long long> prefix_count;
    prefix_count[0] = 1;
    
    long long current_sum = 0;
    long long result = 0;
    
    for(long long i = 0; i < N; ++i) {
        current_sum += A[i];
        current_sum %= M;
        
        if(prefix_count.find(current_sum) != prefix_count.end()) {
            result += prefix_count[current_sum];
        }
        
        prefix_count[current_sum]++;
    }
    
    cout << result << endl;
    
    return 0;
}
