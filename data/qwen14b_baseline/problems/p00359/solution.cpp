#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int W, H, N;
    cin >> W >> H >> N;

    vector<int> x(N);
    vector<int> y(N);

    for (int i = 0; i < N; ++i) {
        cin >> x[i] >> y[i];
    }

    sort(x.begin(), x.end());
    sort(y.begin(), y.end());

    int min_cost = 0;

    // Calculate the minimum cost to cover all x coordinates
    if (N > 0) {
        min_cost += max(x[N - 1] - x[0], W - 1 - x[N - 1] + x[0]);
    }

    // Calculate the minimum cost to cover all y coordinates
    if (N > 0) {
        min_cost += max(y[N - 1] - y[0], H - 1 - y[N - 1] + y[0]);
    }

    cout << min_cost << endl;

    return 0;
}
