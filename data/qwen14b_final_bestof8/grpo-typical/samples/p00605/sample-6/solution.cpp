#include <iostream>
#include <cstring>

using namespace std;

int main() {
    const int MAX_N = 100;
    const int MAX_K = 100;
    int a[MAX_K];
    int n, k;

    while (true) {
        cin >> n >> k;
        if (n == 0 && k == 0) break;

        for (int i = 0; i < k; ++i) {
            cin >> a[i];
        }

        bool can_serve_all = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                int t;
                cin >> t;
                a[j] -= t;
            }
            for (int j = 0; j < k; ++j) {
                if (a[j] < 0) {
                    can_serve_all = false;
                    break;
                }
            }
            if (!can_serve_all) break;
        }

        cout << (can_serve_all ? "Yes" : "No") << '\n';
    }
    return 0;
}
