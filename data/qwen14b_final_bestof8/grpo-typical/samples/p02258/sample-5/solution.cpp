#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n <= 1) {
        cout << "-1\n";
        return 0;
    }

    int R[n];
    for (int i = 0; i < n; ++i) {
        cin >> R[i];
    }

    int max_diff = -2000000000;
    int min_val = R[0];

    for (int i = 1; i < n; ++i) {
        if (R[i] > min_val) {
            max_diff = max(max_diff, R[i] - min_val);
        }
        min_val = min(min_val, R[i]);
    }

    cout << max_diff << '\n';
    return 0;
}
