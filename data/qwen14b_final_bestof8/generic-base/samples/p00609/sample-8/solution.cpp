#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Point {
    ll x, y;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int AN, BN, R;
    while(cin >> AN >> BN >> R) {
        if(AN == 0 && BN == 0) break;
        
        vector<Point> planes(AN);
        vector<Point> bullets(BN);
        
        for(auto &p : planes) cin >> p.x >> p.y;
        for(auto &b : bullets) cin >> b.x >> b.y;
        
        ll total_power = 0;
        for(auto &plane : planes) {
            ll power = 0;
            for(auto &bullet : bullets) {
                ll dx = plane.x - bullet.x;
                ll dy = plane.y - bullet.y;
                if(dx * dx + dy * dy <= (2LL * R) * (2LL * R)) ++power;
            }
            total_power += power;
        }
        
        cout << total_power << "\n";
    }
    
    return 0;
}
