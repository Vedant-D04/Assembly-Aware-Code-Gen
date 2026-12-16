#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    
    vector<long long> A(N), B(N);
    long long sum_A = 0, sum_B = 0;
    for(int i = 0; i < N; ++i){
        cin >> A[i];
        sum_A += A[i];
    }
    for(int i = 0; i < N; ++i){
        cin >> B[i];
        sum_B += B[i];
    }
    
    if(sum_A < sum_B){
        cout << "-1\n";
        return 0;
    }
    
    vector<pair<long long, int>> diff;
    for(int i = 0; i < N; ++i){
        if(A[i] > B[i]){
            diff.emplace_back(A[i] - B[i], i);
        }
    }
    
    sort(diff.begin(), diff.end(), greater<>());
    
    long long current_sum = sum_A;
    int changes = 0;
    
    for(const auto& [d, idx] : diff){
        if(current_sum <= sum_B){
            break;
        }
        long long to_reduce = min(current_sum - sum_B, d);
        current_sum -= to_reduce;
        changes++;
    }
    
    if(current_sum != sum_B){
        cout << "-1\n";
    }else{
        cout << changes << "\n";
    }
    
    return 0;
}
