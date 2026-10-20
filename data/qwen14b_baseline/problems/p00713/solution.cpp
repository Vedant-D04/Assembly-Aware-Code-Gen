#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    double x, y;
};

double dist(const Point& p1, const Point& p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

int maxPointsInCircle(const vector<Point>& points) {
    int n = points.size();
    if (n == 0) return 0;
    if (n == 1) return 1;

    int maxPoints = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (dist(points[i], points[j]) > 2) continue;

            vector<Point> inside;
            for (int k = 0; k < n; ++k) {
                if (dist(points[k], points[i]) <= 1 && dist(points[k], points[j]) <= 1) {
                    inside.push_back(points[k]);
                }
            }

            maxPoints = max(maxPoints, static_cast<int>(inside.size()));
        }
    }

    return maxPoints;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "0") break;

        int n = stoi(line);
        vector<Point> points(n);

        for (int i = 0; i < n; ++i) {
            cin >> points[i].x >> points[i].y;
        }

        cout << maxPointsInCircle(points) << endl;
    }

    return 0;
}
