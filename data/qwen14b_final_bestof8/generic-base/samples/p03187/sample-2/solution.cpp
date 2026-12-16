#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    sort(X.begin(), X.end());
    long long sum = 0;
    long long prev = 0;
    for(int i = 0; i < N; ++i){
        sum += max(X[i] - prev, L - X[i] + prev);
        prev = X[i];
    }
    cout << sum;
}
