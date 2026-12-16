#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    long long z, w;
    cin >> n >> z >> w;
    vector<long long> a(n);
    for(auto &x: a) cin >> x;
    if(n == 1){
        cout << abs(a[0] - w);
        return 0;
    }
    long long mx = max(abs(a[n-1] - w), abs(z - a[0]));
    for(int i = 1; i < n-1; ++i){
        mx = max(mx, abs(a[i] - w));
        mx = max(mx, abs(z - a[i+1]));
    }
    cout << mx;
}
