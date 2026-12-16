#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    long n, k, e;
    vector<int> a;
    int b[18]; // Maximum k is 18
    cin >> n;
    cin >> k;

    for (int i = 0; i < k; ++i) {
        cin >> e;
        b[i] = e;
    }

    for (int i = 0; i < (1 << k); ++i) {
        int cnt = 0;
        for (int j = 0; j < k; ++j) {
            if (i & (1 << j)) {
                cnt |= (1 << b[j]);
            }
        }
        cout << cnt << ": ";
        for (int j = 0; j < k; ++j) {
            if (i & (1 << j)) {
                cout << b[j] << " ";
            }
        }
        cout << endl;
    }

    return 0;
}
