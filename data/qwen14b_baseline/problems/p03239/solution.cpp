#include <iostream>
#include <vector>
#include <limits>

using namespace std;

int main() {
    int N, T;
    cin >> N >> T;

    int min_cost = numeric_limits<int>::max();
    bool found = false;

    for (int i = 0; i < N; ++i) {
        int c, t;
        cin >> c >> t;
        if (t <= T && c < min_cost) {
            min_cost = c;
            found = true;
        }
    }

    if (found) {
        cout << min_cost << endl;
    } else {
        cout << "TLE" << endl;
    }

    return 0;
}
