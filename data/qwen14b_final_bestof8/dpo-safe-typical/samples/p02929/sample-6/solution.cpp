#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main(){
    int N; cin >> N;
    string S;
    cin >> S;
    
    if(S[0] == 'W' || S[2*N-1] == 'W'){
        cout << 0 << '\n';
        return 0;
    }
    
    int B[2*N];
    B[0] = 1;
    for(int i=1; i<2*N; i++){
        B[i] = (S[i-1] == S[i]) ? (-B[i-1]) : B[i-1];
    }
    
    long long count = 1;
    long long ans = 1;
    for(int i=1; i<2*N; i++){
        if(B[i] == 1){
            count++;
        }
        else {
            ans = (ans * count) % MOD;
            count--;
        }
    }
    
    if(count != 0){
        cout << 0 << '\n';
        return 0;
    }
    
    for(int i=1; i<=N; i++){
        ans = (ans * i) % MOD;
    }
    
    cout << ans << '\n';
}
