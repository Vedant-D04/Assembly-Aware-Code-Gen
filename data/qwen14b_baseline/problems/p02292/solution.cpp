#include <iostream>
#include <vector>

using namespace std;

struct Point {
    int x, y;
};

int ccw(Point p0, Point p1, Point p2) {
    long long val = (p1.x - p0.x) * (long long)(p2.y - p0.y) - (p2.x - p0.x) * (long long)(p1.y - p0.y);
    if (val > 0) return 1; // Counter-clockwise
    if (val < 0) return -1; // Clockwise
    return 0; // Collinear
}

bool onSegment(Point p0, Point p1, Point p2) {
    return (min(p0.x, p1.x) <= p2.x && p2.x <= max(p0.x, p1.x)) &&
           (min(p0.y, p1.y) <= p2.y && p2.y <= max(p0.y, p1.y));
}

int main() {
    Point p0, p1;
    cin >> p0.x >> p0.y >> p1.x >> p1.y;
    
    int q;
    cin >> q;
    
    vector<Point> points(q);
    for (int i = 0; i < q; ++i) {
        cin >> points[i].x >> points[i].y;
    }
    
    for (const auto& p2 : points) {
        int result = ccw(p0, p1, p2);
        if (result == 1) {
            cout << "COUNTER_CLOCKWISE" << endl;
        } else if (result == -1) {
            cout << "CLOCKWISE" << endl;
        } else {
            if (onSegment(p0, p1, p2)) {
                cout << "ON_SEGMENT" << endl;
            } else if ((p0.x - p2.x) * (p1.x - p2.x) < 0) {
                cout << "ONLINE_BACK" << endl;
            } else {
                cout << "ONLINE_FRONT" << endl;
            }
        }
    }
    
    return 0;
}
