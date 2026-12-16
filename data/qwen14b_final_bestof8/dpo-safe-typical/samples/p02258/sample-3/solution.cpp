#include <iostream>
#include <algorithm>
using namespace std;

constexpr int MAX = 200000;
int R[MAX];

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> R[i];
    }

    int maxv = -2000000000;
    int minimum = R[0];
    int i = 1;

    // Loop unrolling
    for (; i + 3 < n; i += 4) {
        int r0 = R[i], r1 = R[i+1], r2 = R[i+2], r3 = R[i+3];
        int m0 = min(min(r0, r1), min(r2, r3));
        minimum = min(minimum, m0);

        int diff0 = r0 - minimum;
        int diff1 = r1 - minimum;
        int diff2 = r2 - minimum;
        int diff3 = r3 - minimum;

        maxv = max(max(maxv, diff0), max(diff1, max(diff2, diff3)));
    }

    // Process remaining elements
    for (; i < n; ++i) {
        maxv = max(maxv, R[i] - minimum);
        minimum = min(minimum, R[i]);
    }

    cout << maxv << '\n';
    return 0;
}
