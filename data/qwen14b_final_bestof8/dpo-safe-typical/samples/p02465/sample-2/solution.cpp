#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    for(auto& ai : a) cin >> ai;

    int m;
    cin >> m;
    vector<int> b(m);
    for(auto& bi : b) cin >> bi;

    int i = 0, j = 0;
    while(i < n && j < m){
        if(a[i] == b[j]){
            ++i;
            ++j;
        }
        else if(a[i] < b[j]){
            cout << a[i] << '\n';
            ++i;
        }
        else{
            ++j;
        }
    }

    // Print remaining elements of A
    while(i < n){
        cout << a[i] << '\n';
        ++i;
    }

    return 0;
}
