#include <iostream>
using namespace std;

const int MAX_N = 100;
const int MAX_K = 100;

int main() {
    int fridge[MAX_K];
    int vampire[MAX_N][MAX_K];
    int n, k, t;

    while (true) {
        cin >> n >> k;
        if (n == 0 && k == 0) break;

        for (int i = 0; i < k; ++i) {
            cin >> fridge[i];
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                cin >> vampire[i][j];
            }
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                fridge[j] -= vampire[i][j];
            }
        }

        bool canServe = true;
        for (int i = 0; i < k; ++i) {
            if (fridge[i] < 0) {
                canServe = false;
                break;
            }
        }

        cout << (canServe ? "Yes" : "No") << '\n';
    }
    return 0;
}
