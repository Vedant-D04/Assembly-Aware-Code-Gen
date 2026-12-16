#include <iostream>
using namespace std;

int main() {
    int a[100];
    int n, k, t;

    while (true) {
        cin >> n >> k;
        if (n == 0 && k == 0) break;

        for (int i = 0; i < k; ++i) {
            cin >> a[i];
        }

        bool canPrepare = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                cin >> t;
                a[j] -= t;
                if (a[j] < 0) {
                    canPrepare = false;
                    break;
                }
            }
            if (!canPrepare) break;
        }

        cout << (canPrepare ? "Yes" : "No") << '\n';
    }
    return 0;
}
