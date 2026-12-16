#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x : a) cin >> x;
    
    map<int, int> freq;
    for(auto x : a) freq[x]++;
    
    int max_count = 0;
    for(auto &[k, v] : freq){
        int count = v;
        if(freq.count(k-1)) count += freq[k-1];
        if(freq.count(k+1)) count += freq[k+1];
        max_count = max(max_count, count);
    }
    
    cout << max_count;
}
