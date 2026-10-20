#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

int main() {
    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;

        vector<Point> positions(N, {0, 0});
        for (int i = 1; i < N; ++i) {
            int ni, di;
            cin >> ni >> di;
            switch (di) {
                case 0: // left
                    positions[i] = {positions[ni].x - 1, positions[ni].y};
                    break;
                case 1: // down
                    positions[i] = {positions[ni].x, positions[ni].y - 1};
                    break;
                case 2: // right
                    positions[i] = {positions[ni].x + 1, positions[ni].y};
                    break;
                case 3: // up
                    positions[i] = {positions[ni].x, positions[ni].y + 1};
                    break;
            }
        }

        int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
        for (const auto& pos : positions) {
            minX = min(minX, pos.x);
            minY = min(minY, pos.y);
            maxX = max(maxX, pos.x);
            maxY = max(maxY, pos.y);
        }

        int width = maxX - minX + 1;
        int height = maxY - minY + 1;
        cout << width << " " << height << endl;
    }
    return 0;
}
