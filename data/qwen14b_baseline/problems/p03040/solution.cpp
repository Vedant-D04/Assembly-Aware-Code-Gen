#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct Line {
    long long a, b;
    mutable long long y;
};

bool operator<(const Line& l1, const Line& l2) {
    return l1.a < l2.a;
}

struct ConvexHullTrick {
    vector<Line> hull;
    
    void add_line(long long a, long long b) {
        Line new_line = {a, b, LLONG_MAX};
        while (!hull.empty() && hull.back().a >= a) {
            hull.pop_back();
        }
        if (!hull.empty()) {
            new_line.y = hull.back().y + (a - hull.back().a) * (b - hull.back().b);
        }
        hull.push_back(new_line);
    }
    
    long long evaluate(long long x) {
        int lo = 0, hi = hull.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (hull[mid].a * x + hull[mid].b <= hull[mid + 1].a * x + hull[mid + 1].b) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return hull[lo].a * x + hull[lo].b;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int Q;
    cin >> Q;
    
    ConvexHullTrick cht;
    long long a, b;
    string query_type;
    
    for (int i = 0; i < Q; ++i) {
        cin >> query_type;
        if (query_type == "1") {
            cin >> a >> b;
            cht.add_line(-2 * a, b + a * a);
        } else if (query_type == "2") {
            long long min_x = cht.hull.front().a;
            long long min_value = cht.evaluate(min_x);
            cout << min_x << " " << min_value << "\n";
        }
    }
    
    return 0;
}
