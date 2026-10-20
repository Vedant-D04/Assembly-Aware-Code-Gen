#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

struct Rectangle {
    int h;
    int w;
};

bool compare(const Rectangle& a, const Rectangle& b) {
    int diagA = a.h * a.h + a.w * a.w;
    int diagB = b.h * b.h + b.w * b.w;
    if (diagA == diagB) {
        return a.h < b.h;
    }
    return diagA < diagB;
}

Rectangle findNextRectangle(int h, int w) {
    Rectangle current = {h, w};
    Rectangle next = {0, 0};
    bool found = false;

    for (int nh = 1; nh <= 150 && !found; ++nh) {
        for (int nw = nh + 1; nw <= 150 && !found; ++nw) {
            Rectangle candidate = {nh, nw};
            if (compare(current, candidate)) {
                next = candidate;
                found = true;
            }
        }
    }

    return next;
}

int main() {
    vector<Rectangle> rectangles;
    int h, w;
    while (cin >> h >> w) {
        if (h == 0 && w == 0) break;
        rectangles.push_back({h, w});
    }

    for (const auto& rect : rectangles) {
        Rectangle next = findNextRectangle(rect.h, rect.w);
        cout << next.h << " " << next.w << endl;
    }

    return 0;
}
