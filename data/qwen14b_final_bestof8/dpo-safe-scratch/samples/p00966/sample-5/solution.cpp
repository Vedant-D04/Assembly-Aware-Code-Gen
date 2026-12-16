#include <bits/stdc++.h>
using namespace std;

struct Interval {
    int start;
    int end;
    int match_start;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long n, a, b, q;
    cin >> n >> a >> b >> q;
    
    vector<pair<int, char>> fixed_positions(a);
    for (int i = 0; i < a; ++i) {
        cin >> fixed_positions[i].first >> fixed_positions[i].second;
    }
    
    vector<Interval> intervals(b);
    for (int i = 0; i < b; ++i) {
        cin >> intervals[i].start >> intervals[i].match_start;
        if (intervals[i].match_start == 0) {
            intervals[i].end = n + 1;
        } else {
            intervals[i].end = intervals[i].start + intervals[i + 1].start - intervals[i].match_start;
        }
    }
    
    vector<char> result(n + 1, '?');
    for (const auto& pos : fixed_positions) {
        result[pos.first] = pos.second;
    }
    
    for (int i = 0; i < b; ++i) {
        const Interval& interval = intervals[i];
        if (interval.match_start != 0) {
            for (int j = 0; j < interval.end - interval.start; ++j) {
                if (result[interval.start + j] == '?' && result[interval.match_start + j] != '?') {
                    result[interval.start + j] = result[interval.match_start + j];
                } else if (result[interval.match_start + j] == '?' && result[interval.start + j] != '?') {
                    result[interval.match_start + j] = result[interval.start + j];
                }
            }
        }
    }
    
    string output;
    for (int i = 0; i < q; ++i) {
        int pos;
        cin >> pos;
        output += result[pos];
    }
    
    cout << output << endl;
    
    return 0;
}
