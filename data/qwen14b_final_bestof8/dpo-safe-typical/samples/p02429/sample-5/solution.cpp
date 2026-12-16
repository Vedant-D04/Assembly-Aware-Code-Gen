#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n, k, e;
    vector<int> a;
    bitset<32> t;
    int b[32];

    cin >> n;
    cin >> k;

    memset(b, 0, sizeof(b));

    for (int i = 0; i < k; ++i) {
        cin >> e;
        t.set(e);
        b[i] = e;
    }

    for (int i = 0; i < (1 << k); ++i) {
        int cnt = 0;
        for (int j = 0; j < k; ++j) {
            if ((i >> j) & 1) {
                cnt |= (1 << b[j]);
            }
        }
        cout << cnt << ":";
        for (int j = 0; j < k; ++j) {
            if ((i >> j) & 1) {
                cout << " " << b[j];
            }
        }
        cout << endl;
    }

    return 0;
}
