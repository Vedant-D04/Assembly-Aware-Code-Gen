#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point {
    double x, y;
};

struct Line {
    Point p1, p2;
};

double dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}

double cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

Point reflect(Point p, Line l) {
    Point v = {l.p2.x - l.p1.x, l.p2.y - l.p1.y};
    Point w = {p.x - l.p1.x, p.y - l.p1.y};
    double c = 2 * dot(v, w) / dot(v, v);
    Point r = {w.x - c * v.x, w.y - c * v.y};
    return {r.x + l.p1.x, r.y + l.p1.y};
}

bool isInsideRoom(Point p) {
    return p.x >= 0 && p.x <= 8 && p.y >= 0 && p.y <= 8;
}

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == -1) break;
        
        vector<Line> mirrors(n);
        for (int i = 0; i < n; ++i) {
            char d;
            int x, y;
            cin >> d >> x >> y;
            if (d == 'x') {
                mirrors[i] = {{x, y}, {x + 1, y}};
            } else {
                mirrors[i] = {{x, y}, {x, y + 1}};
            }
        }
        
        Point thief = {0.75, 0.25};
        Point target = {1, 0.5};
        
        for (int i = 0; i < 1000; ++i) {
            bool reflected = false;
            for (const auto& mirror : mirrors) {
                if (cross({thief.x - mirror.p1.x, thief.y - mirror.p1.y}, {mirror.p2.x - mirror.p1.x, mirror.p2.y - mirror.p1.y}) == 0) {
                    continue;
                }
                Point reflectedPoint = reflect(thief, mirror);
                if (isInsideRoom(reflectedPoint)) {
                    thief = reflectedPoint;
                    reflected = true;
                    break;
                }
            }
            if (!reflected) break;
        }
        
        cout << int(thief.x * 100) << " " << int(thief.y * 100) << endl;
    }
    return 0;
}
