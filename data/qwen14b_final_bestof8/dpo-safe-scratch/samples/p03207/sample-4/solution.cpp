#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> prices(n);
    for(auto &x:prices) cin >> x;
    sort(prices.begin(), prices.end());
    long long sum = 0;
    for(int i=0;i<n;i++){
        if(i==n-1) sum += prices[i]/2;
        else sum += prices[i];
    }
    cout << sum;
}
