#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// Define a simple point structure
struct Point {
    int x, y;
};

// Comparator for sorting points
bool comparePoints(const Point& p1, const Point& p2) {
    return p1.x < p2.x || (p1.x == p2.x && p1.y < p2.y);
}

int main() {
    while (true) {
        int AN, BN, R;
        cin >> AN >> BN >> R;
        if (AN == 0 && BN == 0) break;

        // Read and store the points
        vector<Point> combatPlanes(AN);
        vector<Point> energyBullets(BN);

        for (int i = 0; i < AN; ++i) {
            cin >> combatPlanes[i].x >> combatPlanes[i].y;
        }

        for (int i = 0; i < BN; ++i) {
            cin >> energyBullets[i].x >> energyBullets[i].y;
        }

        // Sort the points
        sort(combatPlanes.begin(), combatPlanes.end(), comparePoints);
        sort(energyBullets.begin(), energyBullets.end(), comparePoints);

        // Calculate the total fighting power using accumulate with a lambda function
        int fightingPower = accumulate(combatPlanes.begin(), combatPlanes.end(), 0,
                                     [&](int acc, const auto& p) {
                                         int dx = p.x - energyBullets[0].x;
                                         int dy = p.y - energyBullets[0].y;
                                         return acc + (dx * dx + dy * dy <= 4 * R * R);
                                     });

        cout << fightingPower << endl;
    }

    return 0;
}
