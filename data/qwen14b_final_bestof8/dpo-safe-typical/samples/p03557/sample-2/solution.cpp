#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    for(int &a : A) cin >> a;
    for(int &b : B) cin >> b;
    for(int &c : C) cin >> c;
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long ans = 0;
    for(int i = 0; i < n; i++){
        int bi = B[i];
        auto ita = lower_bound(A.begin(), A.end(), bi);
        auto itc = upper_bound(C.begin(), C.end(), bi);
        ans += (ita - A.begin()) * (C.end() - itc);
    }
    
    cout << ans << "\n";
}
