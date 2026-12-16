#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n, k, e;
    vector<int> a;
    int b[18];  // Maximum possible k is 18
    cin >> n;
    cin >> k;

    for (int i = 0; i < k; i++) {
        cin >> e;
        b[i] = e;
    }

    for (int i = 0; i < (1 << k); i++) {
        int cnt = 0;
        for (int j = 0; j < k; j++) {
            if (i & (1 << j)) {
                cnt |= (1 << b[j]);
            }
        }
        cout << cnt << ": ";
        bool first = true;
        for (int j = 0; j < k; j++) {
            if (i & (1 << j)) {
                if (!first) cout << " ";
                cout << b[j];
                first = false;
            }
        }
        cout << endl;
    }

    return 0;
}
