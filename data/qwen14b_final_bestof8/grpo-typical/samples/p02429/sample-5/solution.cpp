#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k, e;
    vector<int> a;
    int b[18]; // Since k <= 18, we can use a fixed-size array

    cin >> n;
    cin >> k;

    for (int i = 0; i < k; ++i) {
        cin >> e;
        b[i] = e;
    }

    for (int mask = 0; mask < (1 << k); ++mask) {
        int cnt = 0;
        cout << cnt << ":";

        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                cnt |= (1 << b[j]);
                cout << " " << b[j];
            }
        }

        cout << endl;
    }

    return 0;
}
