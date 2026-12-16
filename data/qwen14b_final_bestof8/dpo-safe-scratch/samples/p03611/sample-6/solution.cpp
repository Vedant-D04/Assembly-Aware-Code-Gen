#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x:a) cin >> x;
    map<int,int> freq;
    for(auto x:a) freq[x]++;
    int mx = 0;
    for(auto &[key,val]:freq){
        int cnt = val;
        if(freq.count(key-1)){
            cnt += freq[key-1];
        }
        if(freq.count(key+1)){
            cnt += freq[key+1];
        }
        mx = max(mx,cnt);
    }
    cout << mx;
}
