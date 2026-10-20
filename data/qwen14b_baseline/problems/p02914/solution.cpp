#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<ull> A(N);
    for(auto &x : A) cin >> x;
    
    ull total_xor = 0;
    for(auto x : A) total_xor ^= x;
    
    ull max_beauty = 0;
    for(int i = 0; i < N; ++i){
        ull red_xor = 0;
        ull blue_xor = 0;
        for(int j = 0; j < N; ++j){
            if(j == i){
                red_xor ^= A[j];
            } else {
                blue_xor ^= A[j];
            }
        }
        max_beauty = max(max_beauty, red_xor + blue_xor);
    }
    
    cout << max_beauty << "\n";
    return 0;
}
