#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Event {
    int x;
    bool start;
    int idx;
};

bool compare(const Event &a, const Event &b) {
    if (a.x != b.x) return a.x < b.x;
    return a.start > b.start;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    vector<vector<int>> rectangles(N, vector<int>(4));
    for (int i = 0; i < N; ++i) {
        cin >> rectangles[i][0] >> rectangles[i][1] >> rectangles[i][2] >> rectangles[i][3];
    }

    vector<Event> events;
    for (int i = 0; i < N; ++i) {
        events.push_back({rectangles[i][0], true, i});
        events.push_back({rectangles[i][2], false, i});
    }
    sort(events.begin(), events.end(), compare);

    map<int, int> active_intervals;
    int current_x = events[0].x;
    ll total_area = 0;

    for (const auto &event : events) {
        if (current_x != event.x) {
            ll width = event.x - current_x;
            ll height = 0;
            int last_y = INT_MIN;
            for (const auto &[y1, y2] : active_intervals) {
                height += max(0, y2 - max(last_y, y1));
                last_y = max(last_y, y2);
            }
            total_area += width * height;
        }
        current_x = event.x;

        if (event.start) {
            active_intervals[rectangles[event.idx][1]] = rectangles[event.idx][3];
        } else {
            active_intervals.erase(rectangles[event.idx][1]);
        }
    }

    cout << total_area << "\n";

    return 0;
}
