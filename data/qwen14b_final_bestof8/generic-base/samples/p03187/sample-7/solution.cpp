#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x: X) cin >> x;
    X.push_back(0);
    sort(X.begin(), X.end());
    long long ans = 0;
    for(int i=0;i<N;i++){
        ans += max(X[i] - X[i+1], L - X[i] + X[i+1]);
    }
    cout << ans;
}
