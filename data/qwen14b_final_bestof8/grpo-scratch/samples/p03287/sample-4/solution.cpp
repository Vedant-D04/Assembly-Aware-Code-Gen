#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    // Prefix sum array
    vector<long long> prefix_sum(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        prefix_sum[i] = prefix_sum[i - 1] + A[i - 1];
    }
    
    // Map to store the frequency of remainders
    unordered_map<long long, int> remainder_count;
    remainder_count[0] = 1; // To handle the case where the subarray itself is a multiple of M
    
    long long count = 0;
    for (int i = 1; i <= N; ++i) {
        long long current_remainder = (prefix_sum[i] % M + M) % M; // Ensure non-negative remainder
        if (remainder_count.find(current_remainder) != remainder_count.end()) {
            count += remainder_count[current_remainder];
        }
        remainder_count[current_remainder]++;
    }
    
    cout << count << endl;
    
    return 0;
}
