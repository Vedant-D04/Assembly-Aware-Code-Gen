#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

bool areCollinear(const Point& p1, const Point& p2, const Point& p3) {
    return (p1.y - p2.y) * (p1.x - p3.x) == (p1.y - p3.y) * (p1.x - p2.x);
}

int main() {
    int N, K;
    cin >> N >> K;
    
    vector<Point> points(N);
    for (int i = 0; i < N; ++i) {
        cin >> points[i].x >> points[i].y;
    }
    
    if (K == N) {
        // Check if all points are collinear
        bool allCollinear = true;
        for (int i = 1; i < N; ++i) {
            if (!areCollinear(points[0], points[i], points[(i + 1) % N])) {
                allCollinear = false;
                break;
            }
        }
        cout << (allCollinear ? 1 : 0);
        return 0;
    }
    
    // Check combinations of K points
    for (int i = 0; i <= N - K; ++i) {
        for (int j = i + 1; j <= N - K + 1; ++j) {
            for (int l = j + 1; l <= N; ++l) {
                if (areCollinear(points[i], points[j], points[l])) {
                    cout << 1;
                    return 0;
                }
            }
        }
    }
    
    cout << 0;
    return 0;
}
