#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

bool compareX(const Point &p1, const Point &p2) {
    return p1.x < p2.x;
}

bool compareY(const Point &p1, const Point &p2) {
    return p1.y < p2.y;
}

int main() {
    int AN, BN, R;
    while (scanf("%d %d %d", &AN, &BN, &R) == 3 && AN != 0 && BN != 0) {
        vector<Point> combat_planes(AN);
        vector<Point> energy_bullets(BN);

        for (int i = 0; i < AN; ++i) {
            scanf("%d %d", &combat_planes[i].x, &combat_planes[i].y);
        }
        for (int i = 0; i < BN; ++i) {
            scanf("%d %d", &energy_bullets[i].x, &energy_bullets[i].y);
        }

        sort(combat_planes.begin(), combat_planes.end(), compareX);
        sort(energy_bullets.begin(), energy_bullets.end(), compareX);

        int total_fighting_power = 0;
        for (const auto &plane : combat_planes) {
            int count = 0;
            for (const auto &bullet : energy_bullets) {
                if (abs(plane.x - bullet.x) <= 2 * R) {
                    if (abs(plane.y - bullet.y) <= 2 * R) {
                        int dx = plane.x - bullet.x;
                        int dy = plane.y - bullet.y;
                        if (dx * dx + dy * dy <= 4 * R * R) {
                            ++count;
                        }
                    }
                } else {
                    break;
                }
            }
            total_fighting_power += count;
        }

        printf("%d\n", total_fighting_power);
    }

    return 0;
}
