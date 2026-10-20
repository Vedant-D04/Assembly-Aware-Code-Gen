#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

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

int minCost(vector<Point> &points, int n) {
    if (n <= 1) return 0;

    vector<Point> sortedByX = points;
    vector<Point> sortedByY = points;

    sort(sortedByX.begin(), sortedByX.end(), compareX);
    sort(sortedByY.begin(), sortedByY.end(), compareY);

    int mid = n / 2;
    vector<Point> leftX(sortedByX.begin(), sortedByX.begin() + mid);
    vector<Point> rightX(sortedByX.begin() + mid, sortedByX.end());

    vector<Point> leftY(sortedByY.begin(), sortedByY.begin() + mid);
    vector<Point> rightY(sortedByY.begin() + mid, sortedByY.end());

    int cost = minCost(leftX, mid) + minCost(rightX, n - mid);

    vector<Point> strip;
    for (int i = 0; i < n; i++) {
        if (abs(points[i].x - sortedByX[mid].x) < cost) {
            strip.push_back(points[i]);
        }
    }

    sort(strip.begin(), strip.end(), compareY);

    for (int i = 0; i < strip.size(); i++) {
        for (int j = i + 1; j < strip.size() && (strip[j].y - strip[i].y) < cost; j++) {
            cost = min(cost, min(abs(strip[i].x - strip[j].x), abs(strip[i].y - strip[j].y)));
        }
    }

    return cost;
}

int main() {
    int N;
    cin >> N;
    vector<Point> points(N);
    for (int i = 0; i < N; i++) {
        cin >> points[i].x >> points[i].y;
    }

    cout << minCost(points, N) << endl;

    return 0;
}
