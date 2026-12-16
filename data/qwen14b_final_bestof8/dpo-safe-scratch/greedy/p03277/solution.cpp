#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x:a) cin >> x;
    multiset<int> s;
    for(int i=0;i<n;++i){
        s.insert(a[i]);
        if(i>=n/2){
            if(n%2==1){
                cout << *next(s.begin(),n/2) << "\n";
            }
            else{
                auto it = next(s.begin(),n/2-1);
                cout << (*it+*next(it))/2 << "\n";
            }
            s.erase(s.find(a[i-n/2]));
        }
    }
}
