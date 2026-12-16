#include <bits/stdc++.h>
using namespace std;

int main(){
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(long long &x : X) cin >> x;
    sort(X.begin(), X.end());
    
    long long ans = 0;
    ans += min(X[0], L - X.back());
    for(int i = 1; i < N; ++i){
        ans += X[i] - X[i-1];
    }
    cout << ans << endl;
    return 0;
}
