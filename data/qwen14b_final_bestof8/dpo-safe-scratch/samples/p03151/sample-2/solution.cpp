#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<ll> A(n);
    vector<ll> B(n);
    ll sum_A=0,sum_B=0;
    for(int i=0;i<n;i++){
        cin >> A[i];
        sum_A += A[i];
    }
    for(int i=0;i<n;i++){
        cin >> B[i];
        sum_B += B[i];
    }
    if(sum_A<sum_B){
        cout << -1;
        return 0;
    }
    sort(A.begin(),A.end(),greater<ll>());
    sort(B.begin(),B.end());
    ll res = 0;
    for(int i=0;i<n;i++){
        if(A[i]>B[i]){
            res+=(A[i]-B[i]);
        }
    }
    cout << res;
    return 0;
}
