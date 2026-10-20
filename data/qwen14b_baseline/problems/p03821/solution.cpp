#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N), B(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i] >> B[i];
    }
    
    long long total_presses = 0;
    long long current_sum = 0;
    
    for(int i = 0; i < N; ++i) {
        long long needed = ((A[i] + current_sum) / B[i]) * B[i];
        if(needed > A[i] + current_sum) {
            total_presses += (needed - A[i] - current_sum) / B[i];
        }
        current_sum += B[i];
    }
    
    cout << total_presses << endl;
    
    return 0;
}
