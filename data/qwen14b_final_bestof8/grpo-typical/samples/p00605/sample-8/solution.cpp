#include <iostream>

using namespace std;

int main() {
    int n, k;
    const int MAX_K = 100;
    int s[MAX_K], b[100][MAX_K];

    while (true) {
        cin >> n >> k;
        if (n == 0 && k == 0) break;

        for (int i = 0; i < k; ++i) {
            cin >> s[i];
        }

        bool canPrepare = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                cin >> b[i][j];
            }
            for (int j = 0; j < k; ++j) {
                s[j] -= b[i][j];
                if (s[j] < 0) {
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
