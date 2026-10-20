#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long R, C, N;
    cin >> R >> C >> N;

    vector<pair<long long, long long>> points(N * 2);
    for (long long i = 0; i < N; ++i) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        points[i * 2] = {x1, y1};
        points[i * 2 + 1] = {x2, y2};
    }

    // Sort points by x-coordinate, and by y-coordinate if x-coordinates are equal
    sort(points.begin(), points.end());

    // Check if we can connect all pairs without crossing
    bool possible = true;
    for (long long i = 0; i < N * 2; i += 2) {
        long long x1 = points[i].first, y1 = points[i].second;
        long long x2 = points[i + 1].first, y2 = points[i + 1].second;

        // Ensure x1 <= x2
        if (x1 > x2) swap(x1, x2);

        // Check if there is any point between (x1, y1) and (x2, y2)
        for (long long j = i + 2; j < N * 2; ++j) {
            long long x = points[j].first, y = points[j].second;
            if (x1 <= x && x <= x2 && (y == y1 || y == y2)) {
                possible = false;
                break;
            }
        }
        if (!possible) break;
    }

    if (possible) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
