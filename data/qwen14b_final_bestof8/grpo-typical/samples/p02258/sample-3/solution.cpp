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
        int r1 = R[i], r2 = R[i+1], r3 = R[i+2], r4 = R[i+3];
        
        maxv = max({maxv, r1-minimum, r2-minimum, r3-minimum, r4-minimum});
        minimum = min({minimum, r1, r2, r3, r4});
    }

    // Handle remaining elements
    for (; i < n; ++i) {
        maxv = max(maxv, R[i] - minimum);
        minimum = min(minimum, R[i]);
    }

    cout << maxv << '\n';
    return 0;
}
