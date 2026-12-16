#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long N, M;
    cin >> N >> M;
    vector<long long> A(N);
    for(auto &x : A){
        cin >> x;
    }
    // prefix sum
    for(int i=1;i<N;i++){
        A[i] += A[i-1];
    }
    unordered_map<long long, long long> mp;
    long long ans = 0;
    for(int i=0;i<N;i++){
        if(A[i] % M == 0){
            ans++;
        }
        ans += mp[(A[i] % M + M) % M]++;
    }
    cout << ans;
}
