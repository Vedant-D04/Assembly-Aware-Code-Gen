#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    long n, k, e;
    vector<int> a;
    bitset<32> m;
    bitset<32> t;
    bitset<32> tmp;
    int b[32];
    cin >> n;

    cin >> k;

    memset(b, 0, sizeof(b));
    vector<int> powers_of_2(k);

    for (int ii = 0; ii < k; ii++) {
        cin >> e;
        t.set(e);
        b[ii] = e;
        powers_of_2[ii] = 1 << e;  // Precompute powers of 2
    }

    for (int ii = 0; ii < (1 << k); ii++) {
        int cnt = 0;
        tmp = ii;

        for (int jj = 0; jj < k; jj++) {
            if (tmp.test(jj)) {
                cnt += powers_of_2[jj];  // Use precomputed powers of 2
            }
        }
        cout << cnt << ":";

        for (int jj = 0; jj < k; jj++) {
            if (tmp.test(jj)) {
                cout << " " << b[jj];
            }
        }

        cout << endl;
    }
    return 0;
}
