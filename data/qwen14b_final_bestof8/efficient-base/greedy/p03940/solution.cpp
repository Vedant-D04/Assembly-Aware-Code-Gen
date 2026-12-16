#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long E, T;
    cin >> N >> E >> T;

    vector<long long> x(N);
    for(auto &xi : x) cin >> xi;

    long long ans = 0;
    for(int i = 0; i < N; ++i){
        ans += max(0LL, T - (x[i] - (i == 0 ? 0 : x[i-1])));
    }
    ans += E - x.back();

    cout << ans << '\n';
}
