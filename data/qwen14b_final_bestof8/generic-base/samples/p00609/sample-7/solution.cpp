#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point {
    int x, y;
};

bool withinRange(const Point& a, const Point& b, int r) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) <= (4 * r * r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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
                if (withinRange(plane, bullet, R)) {
                    ++power;
                }
            }
            totalPower += power;
        }

        cout << totalPower << '\n';
    }

    return 0;
}
