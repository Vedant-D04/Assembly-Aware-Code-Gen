#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {
    int an, bn, r;
    vector<pair<int, int>> planes;
    vector<pair<int, int>> bullets;
    
    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        planes.clear();
        bullets.clear();
        
        for (int i = 0; i < an; ++i) {
            int x, y;
            cin >> x >> y;
            planes.emplace_back(x, y);
        }
        
        for (int i = 0; i < bn; ++i) {
            int x, y;
            cin >> x >> y;
            bullets.emplace_back(x, y);
        }
        
        sort(bullets.begin(), bullets.end());
        
        int sum = 0;
        for (const auto& plane : planes) {
            int minX = max(0, plane.first - 4 * r);
            int maxX = min(9999, plane.first + 4 * r);
            
            for (int x = minX; x <= maxX; ++x) {
                auto it = lower_bound(bullets.begin(), bullets.end(), make_pair(x, plane.second - 4 * r));
                auto end = upper_bound(it, bullets.end(), make_pair(x, plane.second + 4 * r));
                
                sum += distance(it, end);
            }
        }
        
        cout << sum << '\n';
    }
    
    return 0;
}
