#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    vector<int> prefix(N + 1, 0);
    for(int i = 0; i < 2 * N; ++i){
        prefix[i + 1] = prefix[i] + (S[i] == 'B');
    }
    
    long long ans = 1;
    for(int i = 0; i < N; ++i){
        int black_count = prefix[2 * N] - 2 * prefix[i];
        if(black_count % 2 != 0){
            cout << "0\n";
            return 0;
        }
        black_count /= 2;
        ans = ans * (black_count + 1) % MOD;
    }
    
    cout << ans << "\n";
    return 0;
}
