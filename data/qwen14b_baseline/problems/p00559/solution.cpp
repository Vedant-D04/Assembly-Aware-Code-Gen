#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, Q, S, T;
    cin >> N >> Q >> S >> T;
    
    vector<int> A(N + 1);
    for(int i = 1; i <= N; ++i){
        cin >> A[i];
    }
    
    auto calc_temp = [&](const vector<int>& altitudes) -> int {
        int temp = 0;
        for(int i = 1; i <= N; ++i){
            if(altitudes[i - 1] < altitudes[i]){
                temp -= S * (altitudes[i] - altitudes[i - 1]);
            } else {
                temp += T * (altitudes[i] - altitudes[i - 1]);
            }
        }
        return temp;
    };
    
    for(int q = 0; q < Q; ++q){
        int L, R, X;
        cin >> L >> R >> X;
        
        for(int k = L; k <= R; ++k){
            A[k] += X;
        }
        
        cout << calc_temp(A) << "\n";
    }
    
    return 0;
}
