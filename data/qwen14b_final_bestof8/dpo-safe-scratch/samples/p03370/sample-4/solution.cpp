#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, x;
    cin >> n >> x;
    vector<int> m(n);
    for(auto &mi: m) cin >> mi;
    
    // sort in descending order
    sort(m.begin(), m.end(), greater<int>());
    
    int sum = accumulate(m.begin(), m.end(), 0);
    if(sum > x){
        cout << n - 1;
        return 0;
    }
    
    x -= sum;
    
    // now distribute the remaining x grams among the n doughnuts
    int ans = n;
    for(int i=0; i<n; ++i){
        int cur = x / m[i];
        ans += cur;
        x -= cur * m[i];
    }
    
    cout << ans;
}
