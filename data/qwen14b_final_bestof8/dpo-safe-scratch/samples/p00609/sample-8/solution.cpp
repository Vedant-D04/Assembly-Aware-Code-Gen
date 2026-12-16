#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Point {
    ll x, y;
};

double distance(const Point &p1, const Point &p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int AN, BN, R;
    while(cin >> AN >> BN >> R){
        if(AN == 0 && BN == 0) break;
        
        vector<Point> planes(AN), bullets(BN);
        for(int i=0; i<AN; i++) cin >> planes[i].x >> planes[i].y;
        for(int i=0; i<BN; i++) cin >> bullets[i].x >> bullets[i].y;
        
        ll total_power = 0;
        for(auto &plane : planes){
            int count = 0;
            for(auto &bullet : bullets){
                if(distance(plane, bullet) <= 2 * R) count++;
            }
            total_power += count;
        }
        
        cout << total_power << "\n";
    }
}
