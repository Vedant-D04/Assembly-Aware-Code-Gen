#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> values(N);
    for (int i = 0; i < N; ++i) {
        cin >> values[i];
    }

    vector<bool> visited(N, false);

    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        visited[x] = true;
        visited[y] = true;
    }

    int components = 0;
    long long min_cost = 0;

    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            if (++components > 1) {
                cout << "Impossible\n";
                return 0;
            }
            min_cost += values[i];
        }
    }

    if (components == 0) {
        cout << 0 << "\n";
    } else {
        cout << min_cost << "\n";
    }

    return 0;
}
