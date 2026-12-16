#include <bits/stdc++.h>
using namespace std;

int main(){
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x:X) cin >> x;
    sort(X.begin(), X.end());
    long long ans = 0;
    long long last = 0;
    for(int i=0;i<N;i++){
        ans += min(X[i]-last, L-X[i]+last);
        last = X[i];
    }
    ans += min(L-X[N-1], X[0]+L-X[N-1]);
    cout << ans;
}
