#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

bool compareX(const Point &a, const Point &b) {
    return a.x < b.x;
}

bool compareY(const Point &a, const Point &b) {
    return a.y < b.y;
}

int countInRange(const vector<Point> &points, int x, int y, int R) {
    int count = 0;
    for (const auto &p : points) {
        if ((x - p.x) * (x - p.x) + (y - p.y) * (y - p.y) <= (4 * R * R)) {
            count++;
        }
    }
    return count;
}

int main() {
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
        
        int totalPower = 0;
        
        for (const auto &plane : planes) {
            totalPower += countInRange(bullets, plane.x, plane.y, R);
        }
        
        cout << totalPower << "\n";
    }
    
    return 0;
}
