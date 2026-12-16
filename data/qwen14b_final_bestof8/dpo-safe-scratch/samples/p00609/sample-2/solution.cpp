#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

double dist(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int AN, BN, R;
    while (cin >> AN >> BN >> R) {
        if (AN == 0 && BN == 0) break;
        
        vector<Point> planes(AN), bullets(BN);
        for (int i = 0; i < AN; ++i) {
            cin >> planes[i].x >> planes[i].y;
        }
        for (int i = 0; i < BN; ++i) {
            cin >> bullets[i].x >> bullets[i].y;
        }

        long long total_power = 0;
        for (const auto& plane : planes) {
            int count = 0;
            for (const auto& bullet : bullets) {
                if (dist(plane, bullet) <= 2 * R) {
                    ++count;
                }
            }
            total_power += count;
        }

        cout << total_power << "\n";
    }

    return 0;
}
