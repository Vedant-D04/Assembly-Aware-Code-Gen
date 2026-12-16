#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

bool comparePoints(const Point& p1, const Point& p2) {
    return p1.x < p2.x || (p1.x == p2.x && p1.y < p2.y);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int AN, BN, R;
        cin >> AN >> BN >> R;

        if (AN == 0 && BN == 0) break;

        vector<Point> combatPlanes(AN);
        vector<Point> energyBullets(BN);

        for (int i = 0; i < AN; ++i) {
            cin >> combatPlanes[i].x >> combatPlanes[i].y;
        }

        for (int i = 0; i < BN; ++i) {
            cin >> energyBullets[i].x >> energyBullets[i].y;
        }

        sort(combatPlanes.begin(), combatPlanes.end(), comparePoints);
        sort(energyBullets.begin(), energyBullets.end(), comparePoints);

        int fightingPower = 0;
        int j = 0;
        for (int i = 0; i < AN; ++i) {
            while (j < BN && sqrt((combatPlanes[i].x - energyBullets[j].x) * (combatPlanes[i].x - energyBullets[j].x) + 
                                     (combatPlanes[i].y - energyBullets[j].y) * (combatPlanes[i].y - energyBullets[j].y)) <= 2 * R) {
                ++j;
            }
            fightingPower += j;
        }

        cout << fightingPower << endl;
    }

    return 0;
}
