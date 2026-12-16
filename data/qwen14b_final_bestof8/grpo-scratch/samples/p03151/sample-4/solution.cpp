#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N), B(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    
    long long total_A = 0;
    long long total_B = 0;
    vector<long long> diff(N);
    
    for(int i = 0; i < N; ++i) {
        total_A += A[i];
        total_B += B[i];
        if(B[i] > A[i]) {
            diff[i] = B[i] - A[i];
        }
    }
    
    if(total_A < total_B) {
        cout << -1 << endl;
        return 0;
    }
    
    sort(diff.begin(), diff.end());
    reverse(diff.begin(), diff.end());
    
    long long needed_diff = total_A - total_B;
    int changes = 0;
    
    for(long long d : diff) {
        if(needed_diff <= 0) break;
        needed_diff -= d;
        ++changes;
    }
    
    if(needed_diff > 0) {
        cout << -1 << endl;
    } else {
        cout << changes << endl;
    }
    
    return 0;
}
