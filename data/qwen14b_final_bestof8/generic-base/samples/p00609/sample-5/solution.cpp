#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int AN, BN, R;
        cin >> AN >> BN >> R;
        if (AN == 0 && BN == 0) break;

        vector<Point> planes(AN);
        vector<Point> bullets(BN);

        for (int i = 0; i < AN; ++i) {
            cin >> planes[i].x >> planes[i].y;
        }
        for (int i = 0; i < BN; ++i) {
            cin >> bullets[i].x >> bullets[i].y;
        }

        int total_fighting_power = 0;

        for (const auto& plane : planes) {
            int count = 0;
            for (const auto& bullet : bullets) {
                int dx = plane.x - bullet.x;
                int dy = plane.y - bullet.y;
                if (dx * dx + dy * dy <= 4 * R * R) {
                    ++count;
                }
            }
            total_fighting_power += count;
        }

        cout << total_fighting_power << "\n";
    }

    return 0;
}
