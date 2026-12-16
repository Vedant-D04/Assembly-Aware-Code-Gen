#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};

double distanceSquared(const Point& p1, const Point& p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    while (true) {
        int AN, BN, R;
        cin >> AN >> BN >> R;
        if (AN == 0 && BN == 0) break;
        
        vector<Point> planes(AN), bullets(BN);
        for (auto &p : planes) cin >> p.x >> p.y;
        for (auto &b : bullets) cin >> b.x >> b.y;
        
        int totalFightingPower = 0;
        for (const auto &plane : planes) {
            int count = 0;
            for (const auto &bullet : bullets) {
                if (distanceSquared(plane, bullet) <= 4 * R * R) {
                    ++count;
                }
            }
            totalFightingPower += count;
        }
        
        cout << totalFightingPower << '\n';
    }
    
    return 0;
}
