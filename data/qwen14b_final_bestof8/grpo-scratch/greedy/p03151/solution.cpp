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
    
    long long total_A = 0;
    long long total_B = 0;
    
    for(int i = 0; i < N; ++i) {
        total_A += A[i];
        total_B += B[i];
    }
    
    if(total_A < total_B) {
        cout << -1 << endl;
        return 0;
    }
    
    vector<pair<long long, int>> diff;
    
    for(int i = 0; i < N; ++i) {
        if(A[i] > B[i]) {
            diff.push_back({A[i] - B[i], i});
        }
    }
    
    sort(diff.begin(), diff.end(), greater<pair<long long, int>>());
    
    long long current_sum = total_A;
    int changes = 0;
    
    for(const auto& p : diff) {
        if(current_sum <= total_B) {
            break;
        }
        long long reduce = min(current_sum - total_B, p.first);
        current_sum -= reduce;
        changes++;
    }
    
    if(current_sum != total_B) {
        cout << -1 << endl;
    } else {
        cout << changes << endl;
    }
    
    return 0;
}
