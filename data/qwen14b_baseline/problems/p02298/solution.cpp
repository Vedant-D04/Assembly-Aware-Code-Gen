#include <iostream>
#include <vector>

using namespace std;

struct Point {
    int x, y;
};

int cross_product(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

bool is_convex(const vector<Point>& points) {
    int n = points.size();
    if (n < 3) return false;

    int sign = 0;
    for (int i = 0; i < n; ++i) {
        int cross = cross_product(points[i], points[(i + 1) % n], points[(i + 2) % n]);
        if (cross != 0) {
            if (sign == 0) {
                sign = cross > 0 ? 1 : -1;
            } else if (cross * sign < 0) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    int n;
    cin >> n;
    vector<Point> points(n);
    for (int i = 0; i < n; ++i) {
        cin >> points[i].x >> points[i].y;
    }

    if (is_convex(points)) {
        cout << "1" << endl;
    } else {
        cout << "0" << endl;
    }

    return 0;
}
