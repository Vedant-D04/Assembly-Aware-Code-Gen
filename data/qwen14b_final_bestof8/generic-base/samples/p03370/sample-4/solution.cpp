#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, x;
    cin >> n >> x;
    vector<int> m(n);
    for(auto &mi: m) cin >> mi;
    
    // Calculate the sum of the minimum required Moto for each type of doughnut
    int sum_min = accumulate(m.begin(), m.end(), 0);
    x -= sum_min; // Remaining Moto after making one of each type
    
    // Sort the Moto requirements in ascending order
    sort(m.begin(), m.end());
    
    // Greedily add more doughnuts of the type that requires the least Moto
    int ans = n; // Start with one of each type
    for(int i=0; i<n && x >= m[i]; ++i){
        int num = x / m[i];
        ans += num;
        x -= num * m[i];
    }
    
    cout << ans << '\n';
}
