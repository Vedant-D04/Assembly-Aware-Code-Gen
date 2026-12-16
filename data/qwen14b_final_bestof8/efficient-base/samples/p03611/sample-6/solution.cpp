#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    for(auto &x: arr) cin >> x;
    
    vector<int> freq(200001, 0);
    for(int x: arr){
        freq[x]++;
        if(x > 0) freq[x-1]++;
        if(x < 100000) freq[x+1]++;
    }
    
    cout << *max_element(freq.begin(), freq.end()) << '\n';
    
    return 0;
}
