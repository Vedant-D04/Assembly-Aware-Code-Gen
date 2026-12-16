#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; ++i){
        cin >> a[i];
    }
    deque<int> b;
    for(int i = 0; i < n; ++i){
        b.push_back(a[i]);
        reverse(b.begin(), b.end());
    }
    for(auto it = b.begin(); it != b.end(); ++it){
        if(it != b.begin()) cout << " ";
        cout << *it;
    }
    cout << "\n";
}
