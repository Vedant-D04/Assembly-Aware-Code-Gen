#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<long long> a(n);
    for(auto &x : a){
        cin >> x;
    }
    
    vector<long long> all;
    for(int i=0;i<n;i++){
        multiset<long long> window;
        for(int j=i;j<n;j++){
            window.insert(a[j]);
            if(window.size() % 2 == 1){
                auto it = window.begin();
                advance(it, window.size()/2);
                all.push_back(*it);
            }else{
                auto it = window.begin();
                advance(it, window.size()/2 - 1);
                all.push_back(*it);
            }
        }
    }
    
    sort(all.begin(), all.end());
    long long ans = all[all.size()/2];
    cout << ans << "\n";
}
