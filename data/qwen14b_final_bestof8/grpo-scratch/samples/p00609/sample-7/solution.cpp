#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point {
    int x, y;
};

double distance(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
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

        int totalPower = 0;
        for (const auto& plane : planes) {
            int power = 0;
            for (const auto& bullet : bullets) {
                if (distance(plane, bullet) <= 2 * R) {
                    ++power;
                }
            }
            totalPower += power;
        }

        cout << totalPower << endl;
    }

    return 0;
}
