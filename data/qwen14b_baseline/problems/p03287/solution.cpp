#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    long long N, M;
    cin >> N >> M;
    
    vector<long long> A(N);
    for(long long &a : A) cin >> a;
    
    vector<long long> prefix_sum(N + 1, 0);
    for(long long i = 1; i <= N; ++i) {
        prefix_sum[i] = (prefix_sum[i - 1] + A[i - 1]) % M;
    }
    
    unordered_map<long long, long long> count;
    count[0] = 1;
    long long result = 0;
    
    for(long long i = 1; i <= N; ++i) {
        if(count.find(prefix_sum[i]) != count.end()) {
            result += count[prefix_sum[i]];
        }
        count[prefix_sum[i]]++;
    }
    
    cout << result << endl;
    
    return 0;
}
