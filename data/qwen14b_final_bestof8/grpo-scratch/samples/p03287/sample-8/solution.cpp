#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<long long> A(N);
    for(int i = 0; i < N; ++i){
        cin >> A[i];
    }
    
    // Create a prefix sum array
    vector<long long> prefix_sum(N + 1, 0);
    for(int i = 0; i < N; ++i){
        prefix_sum[i + 1] = (prefix_sum[i] + A[i]) % M;
    }
    
    // Use a hashmap to count occurrences of each prefix sum modulo M
    unordered_map<long long, int> count;
    count[0] = 1; // To handle cases where the subarray itself is a valid solution
    
    long long result = 0;
    for(int i = 1; i <= N; ++i){
        long long current_mod = prefix_sum[i];
        if(count.find(current_mod) != count.end()){
            result += count[current_mod];
        }
        count[current_mod]++;
    }
    
    cout << result << endl;
    
    return 0;
}
