#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N);
    vector<long long> B(N);
    
    long long total_A = 0;
    long long total_B = 0;
    
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
        total_A += A[i];
    }
    
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
        total_B += B[i];
    }
    
    if(total_A < total_B) {
        cout << -1 << endl;
        return 0;
    }
    
    vector<pair<long long, int>> diff;
    
    for(int i = 0; i < N; ++i) {
        if(B[i] > A[i]) {
            diff.push_back({B[i] - A[i], i});
        }
    }
    
    sort(diff.begin(), diff.end());
    
    long long current_sum = total_A;
    int changes = 0;
    
    for(auto& p : diff) {
        long long need = p.first;
        if(current_sum >= need) {
            current_sum -= need;
            changes++;
        } else {
            break;
        }
    }
    
    cout << N - changes << endl;
    
    return 0;
}
