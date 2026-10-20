#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point {
    int x, y;
};

double crossProduct(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

bool isStarShaped(const vector<Point>& polygon) {
    int n = polygon.size();
    for (int i = 0; i < n; ++i) {
        bool isCenter = true;
        for (int j = 0; j < n; ++j) {
            if (crossProduct(polygon[i], polygon[(i + 1) % n], polygon[j]) < 0) {
                isCenter = false;
                break;
            }
        }
        if (isCenter) {
            return true;
        }
    }
    return false;
}

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<Point> polygon(n);
        for (int i = 0; i < n; ++i) {
            cin >> polygon[i].x >> polygon[i].y;
        }
        cout << (isStarShaped(polygon) ? 1 : 0) << endl;
    }
    return 0;
}
