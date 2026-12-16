#include <bits/stdc++.h>
using namespace std;

int main(){
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(int i=0;i<N;i++){
        cin >> X[i];
    }
    sort(X.begin(), X.end());
    long long ans = 0;
    long long prev = 0;
    for(int i=0;i<N;i++){
        ans += min((X[i] - prev + L) % L, (prev - X[i] + L) % L);
        prev = X[i];
    }
    ans += min((L - X[N-1] + X[0]) % L, (X[N-1] - X[0] + L) % L);
    cout << ans;
}
