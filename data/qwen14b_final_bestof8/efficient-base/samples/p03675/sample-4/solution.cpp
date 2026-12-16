#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;
    
    vector<int> b;
    b.reserve(n);
    
    for(int i = n-1; i >= 0; --i){
        b.push_back(a[i]);
        reverse(b.begin(), b.end());
    }
    
    for(int i = 0; i < n; ++i){
        if(i > 0) cout << ' ';
        cout << b[i];
    }
    cout << '\n';
    
    return 0;
}
