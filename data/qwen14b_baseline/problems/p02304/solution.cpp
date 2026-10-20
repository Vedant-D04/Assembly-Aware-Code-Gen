#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Segment {
    int x1, y1, x2, y2;
};

bool compareX(const Segment &a, const Segment &b) {
    return a.x1 < b.x1;
}

bool compareY(const Segment &a, const Segment &b) {
    return a.y1 < b.y1;
}

int main() {
    int n;
    cin >> n;
    vector<Segment> segments(n);
    
    for (int i = 0; i < n; ++i) {
        cin >> segments[i].x1 >> segments[i].y1 >> segments[i].x2 >> segments[i].y2;
    }
    
    // Separate horizontal and vertical segments
    vector<Segment> horizontals, verticals;
    for (const auto &seg : segments) {
        if (seg.y1 == seg.y2) {
            horizontals.push_back(seg);
        } else {
            verticals.push_back(seg);
        }
    }
    
    // Sort horizontal segments by x1
    sort(horizontals.begin(), horizontals.end(), compareX);
    
    // Sort vertical segments by y1
    sort(verticals.begin(), verticals.end(), compareY);
    
    int intersections = 0;
    
    // Check intersections between horizontal and vertical segments
    for (const auto &h : horizontals) {
        for (const auto &v : verticals) {
            if (h.y1 <= v.y1 && h.y1 >= v.y2 && v.x1 <= h.x1 && v.x1 >= h.x2) {
                intersections++;
            }
        }
    }
    
    cout << intersections << endl;
    
    return 0;
}
