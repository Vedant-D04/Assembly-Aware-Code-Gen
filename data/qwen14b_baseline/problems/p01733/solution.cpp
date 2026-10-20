#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <numeric>

using namespace std;

typedef long long ll;

struct Point {
    ll x, y;
};

bool operator<(const Point& a, const Point& b) {
    if (a.x == b.x) return a.y < b.y;
    return a.x < b.x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    vector<Point> points(N);
    map<pair<ll, ll>, int> foxCount;

    for (int i = 0; i < N; ++i) {
        ll x, y, w;
        cin >> x >> y >> w;
        points[i] = {x, y};
        foxCount[{x, y}] = w;
    }

    sort(points.begin(), points.end());

    ll bestNumerator = 0;
    ll bestDenominator = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (points[i].x == points[j].x || points[i].y == points[j].y) continue;

            ll x1 = points[i].x, y1 = points[i].y;
            ll x2 = points[j].x, y2 = points[j].y;

            ll area = abs(x1 - x2) * abs(y1 - y2);
            ll N_prime = 0;

            for (const auto& p : points) {
                if (p.x >= min(x1, x2) && p.x <= max(x1, x2) &&
                    p.y >= min(y1, y2) && p.y <= max(y1, y2)) {
                    N_prime += foxCount[{p.x, p.y}];
                }
            }

            ll gcd = __gcd(N_prime, area);
            ll numerator = N_prime / gcd;
            ll denominator = area / gcd;

            if (numerator * bestDenominator > bestNumerator * denominator) {
                bestNumerator = numerator;
                bestDenominator = denominator;
            }
        }
    }

    cout << bestNumerator << " / " << bestDenominator << "\n";

    return 0;
}
