#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    
    vector<long long> A(N);
    vector<long long> B(N);
    
    for(auto &a : A) cin >> a;
    for(auto &b : B) cin >> b;
    
    long long sum_A = accumulate(A.begin(), A.end(), 0LL);
    long long sum_B = accumulate(B.begin(), B.end(), 0LL);
    
    if(sum_A < sum_B){
        cout << -1;
        return 0;
    }
    
    vector<pair<long long, long long>> diff(N);
    for(int i=0; i<N; ++i){
        diff[i] = {A[i] - B[i], i};
    }
    
    sort(diff.begin(), diff.end(), [](const pair<long long, long long> &p1, const pair<long long, long long> &p2){
        return p1.first > p2.first;
    });
    
    long long current_sum = sum_A;
    int changes = 0;
    
    for(const auto &[d, i] : diff){
        if(current_sum == sum_B) break;
        if(d <= 0) continue;
        
        long long max_change = min(d, current_sum - sum_B);
        A[i] -= max_change;
        current_sum -= max_change;
        ++changes;
    }
    
    if(current_sum != sum_B){
        cout << -1;
    } else {
        cout << changes;
    }
    
    return 0;
}
