#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Point {
    long long x, y;
};

bool compareX(const Point &p1, const Point &p2) {
    return p1.x < p2.x;
}

bool compareY(const Point &p1, const Point &p2) {
    return p1.y < p2.y;
}

long long minAreaRect(vector<Point> &points, int K) {
    int N = points.size();
    sort(points.begin(), points.end(), compareX);
    
    long long minArea = LLONG_MAX;
    
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            long long x1 = points[i].x, y1 = points[i].y;
            long long x2 = points[j].x, y2 = points[j].y;
            
            vector<Point> strip;
            for (int k = 0; k < N; ++k) {
                if (points[k].x >= x1 && points[k].x <= x2) {
                    strip.push_back(points[k]);
                }
            }
            
            sort(strip.begin(), strip.end(), compareY);
            
            int count = 0;
            for (int l = 0; l < strip.size(); ++l) {
                for (int m = l + 1; m < strip.size() && strip[m].y - strip[l].y < minArea / (x2 - x1); ++m) {
                    if (++count >= K) {
                        minArea = min(minArea, (x2 - x1) * (strip[m].y - strip[l].y));
                        break;
                    }
                }
            }
        }
    }
    
    return minArea;
}

int main() {
    int N, K;
    cin >> N >> K;
    
    vector<Point> points(N);
    for (int i = 0; i < N; ++i) {
        cin >> points[i].x >> points[i].y;
    }
    
    cout << minAreaRect(points, K) << endl;
    
    return 0;
}
