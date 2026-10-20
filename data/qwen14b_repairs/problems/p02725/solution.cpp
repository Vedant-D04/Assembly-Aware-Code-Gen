#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long K, N;
    cin >> K >> N;
    
    vector<long long> A(N);
    for (long long &a : A) {
        cin >> a;
    }
    
    long long min_distance = LLONG_MAX;
    
    for (long long i = 0; i < N; ++i) {
        long long current_distance = 0;
        
        for (long long j = 0; j < N; ++j) {
            long long diff = abs(A[(i + j) % N] - A[(i + j + 1) % N]);
            current_distance += min(diff, K - diff);
        }
        
        min_distance = min(min_distance, current_distance);
    }
    
    cout << min_distance << endl;
    
    return 0;
}
