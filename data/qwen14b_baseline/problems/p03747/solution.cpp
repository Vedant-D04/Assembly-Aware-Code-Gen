#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, L, T;
    cin >> N >> L >> T;

    vector<pair<int, int>> ants(N);
    for (int i = 0; i < N; ++i) {
        cin >> ants[i].first >> ants[i].second;
    }

    for (auto& ant : ants) {
        int x = ant.first;
        int w = ant.second;

        // Calculate the effective distance traveled
        int distance = T % L;
        if (w == 2) {
            distance = L - distance;
        }

        // Calculate the new position
        int newX = (x + distance) % L;
        cout << newX << endl;
    }

    return 0;
}
