#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }

    long long min_cost = 0;
    for (int i = 0; i < n - 1; ++i) {
        if (w[i] > w[i + 1]) {
            min_cost += w[i] + w[i + 1];
        }
    }

    cout << min_cost << endl;

    return 0;
}
