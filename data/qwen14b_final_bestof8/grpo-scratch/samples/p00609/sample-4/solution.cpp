#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

double squaredDistance(const Point& a, const Point& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

int countCloseBullets(const vector<Point>& planes, const vector<Point>& bullets, int R) {
    int totalPower = 0;
    for (const auto& plane : planes) {
        int power = 0;
        for (const auto& bullet : bullets) {
            if (squaredDistance(plane, bullet) <= 4 * R * R) {
                power++;
            }
        }
        totalPower += power;
    }
    return totalPower;
}

int main() {
    int AN, BN, R;
    while (cin >> AN >> BN >> R) {
        if (AN == 0 && BN == 0) break;
        
        vector<Point> planes(AN);
        vector<Point> bullets(BN);
        
        for (int i = 0; i < AN; ++i) {
            cin >> planes[i].x >> planes[i].y;
        }
        
        for (int i = 0; i < BN; ++i) {
            cin >> bullets[i].x >> bullets[i].y;
        }
        
        int totalPower = countCloseBullets(planes, bullets, R);
        cout << totalPower << endl;
    }
    return 0;
}
