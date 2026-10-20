#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int W, H;
    cin >> W >> H;

    vector<int> p(W - 1);
    for (int i = 0; i < W - 1; ++i) {
        cin >> p[i];
    }

    vector<int> q(H - 1);
    for (int i = 0; i < H - 1; ++i) {
        cin >> q[i];
    }

    // Sort the costs
    sort(p.begin(), p.end());
    sort(q.begin(), q.end());

    long long min_cost = 0;

    // Calculate the minimum cost
    for (int i = 0; i < W - 1; ++i) {
        min_cost += p[i];
    }
    for (int i = 0; i < H - 1; ++i) {
        min_cost += q[i];
    }

    cout << min_cost << endl;

    return 0;
}
