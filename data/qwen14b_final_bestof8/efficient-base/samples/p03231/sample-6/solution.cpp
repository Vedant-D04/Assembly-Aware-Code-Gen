#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;
    
    // Calculate LCM of N and M
    int L = lcm(N, M);
    
    // Check if we can form S and T from the string of length L
    bool valid = true;
    for(int i=0; i<N; ++i){
        if(S[i] != T[i * (M / GCD(N, M)) % M]){
            valid = false;
            break;
        }
    }
    for(int i=0; i<M; ++i){
        if(T[i] != S[i * (N / GCD(N, M)) % N]){
            valid = false;
            break;
        }
    }
    
    if(valid){
        cout << L << '\n';
    } else {
        cout << -1 << '\n';
    }
    
    return 0;
}
