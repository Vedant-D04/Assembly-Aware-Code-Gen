#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#define EPS (1e-10)
#define EQ(a,b) (std::abs((a)-(b)) < EPS)

using namespace std;

int main() {
    int an, bn, r;
    vector<pair<int, int>> planes, bullets;
    int sum;
    
    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        planes.clear();
        bullets.clear();
        
        for (int i = 0; i < an; ++i) {
            int px, py;
            cin >> px >> py;
            planes.emplace_back(px, py);
        }
        
        for (int i = 0; i < bn; ++i) {
            int bx, by;
            cin >> bx >> by;
            bullets.emplace_back(bx, by);
        }
        
        sort(planes.begin(), planes.end());
        sort(bullets.begin(), bullets.end());
        
        sum = 0;
        for (const auto& plane : planes) {
            int px = plane.first;
            int py = plane.second;
            
            int minx = max(0, px - 4 * r);
            int maxx = min(9999, px + 4 * r);
            
            for (const auto& bullet : bullets) {
                int bx = bullet.first;
                int by = bullet.second;
                
                if (bx < minx || bx > maxx) continue;
                
                int dx = px - bx;
                int dy = py - by;
                
                if (dx * dx + dy * dy <= 16 * r * r) {
                    ++sum;
                }
            }
        }
        
        cout << sum << '\n';
    }

    return 0;
}
