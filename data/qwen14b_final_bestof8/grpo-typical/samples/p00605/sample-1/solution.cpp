#include <iostream>
using namespace std;

const int MAX_N = 100;
const int MAX_K = 100;

int main() {
    int fridge[MAX_K];
    int requirements[MAX_N][MAX_K];
    int n, k;

    while (true) {
        cin >> n >> k;
        if (n == 0 && k == 0) break;

        for (int i = 0; i < k; ++i) {
            cin >> fridge[i];
        }

        bool canPrepare = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                cin >> requirements[i][j];
                fridge[j] -= requirements[i][j];
                if (fridge[j] < 0) {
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
