#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N);
    vector<long long> B(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    
    long long sum_A = 0;
    long long sum_B = 0;
    
    for(int i = 0; i < N; ++i) {
        sum_A += A[i];
        sum_B += B[i];
    }
    
    if(sum_A < sum_B) {
        cout << -1 << endl;
        return 0;
    }
    
    vector<pair<long long, long long>> diff(N);
    
    for(int i = 0; i < N; ++i) {
        diff[i] = {A[i] - B[i], i};
    }
    
    sort(diff.begin(), diff.end());
    
    long long current_sum = sum_A;
    int changes = 0;
    
    for(int i = 0; i < N; ++i) {
        long long decrement = min(diff[i].first, current_sum - sum_B);
        current_sum -= decrement;
        if(decrement > 0) {
            changes++;
        }
    }
    
    cout << changes << endl;
    
    return 0;
}
