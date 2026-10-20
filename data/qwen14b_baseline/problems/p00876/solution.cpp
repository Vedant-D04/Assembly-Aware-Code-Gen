#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Swimmer {
    int pace;
    int laps;
};

bool compare(const Swimmer& a, const Swimmer& b) {
    return a.pace < b.pace;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        vector<Swimmer> swimmers(n);
        for (int i = 0; i < n; ++i) {
            cin >> swimmers[i].pace >> swimmers[i].laps;
        }

        sort(swimmers.begin(), swimmers.end(), compare);

        int total_time = 0;
        for (const auto& swimmer : swimmers) {
            int time_for_one_lap = 2 * swimmer.pace;
            int total_laps = swimmer.laps;
            total_time = max(total_time, time_for_one_lap * total_laps);
        }

        cout << total_time << "\n";
    }

    return 0;
}
