#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long X, K;
    cin >> X >> K;
    
    vector<long long> r(K);
    for(auto &x: r) cin >> x;
    
    long long Q;
    cin >> Q;
    
    vector<pair<long long, long long>> queries(Q);
    for(auto &q: queries) cin >> q.first >> q.second;
    
    // Process the queries in order
    for(auto &q: queries){
        long long t = q.first;
        long long a = q.second;
        long long b = X - a;
        
        // Find the last turnover before time t
        auto it = upper_bound(r.begin(), r.end(), t);
        if(it != r.begin()) it--;
        
        long long turnovers = distance(r.begin(), it);
        
        // Calculate the effective time after turnovers
        long long effective_time = t - turnovers * X;
        
        // Determine which bulb is on top
        bool A_on_top = (turnovers % 2 == 0);
        
        if(A_on_top){
            // Sand flows from A to B
            long long sand_dropped = min(a, effective_time);
            cout << a - sand_dropped << "\n";
        } else {
            // Sand flows from B to A
            long long sand_dropped = min(b, effective_time);
            cout << a + sand_dropped << "\n";
        }
    }
}
