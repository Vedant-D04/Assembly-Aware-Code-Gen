#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n < 2) {
        cout << -1 << '\n';
        return 0;
    }

    int R[n];
    for (int i = 0; i < n; ++i) {
        cin >> R[i];
    }

    int maxv = -1;
    int minimum = R[0];

    for (int i = 1; i < n; ++i) {
        if (R[i] > minimum) {
            maxv = max(maxv, R[i] - minimum);
        }
        minimum = min(minimum, R[i]);
    }

    cout << maxv << '\n';

    return 0;
}
