#include <iostream>
#include <cstdlib>

using namespace std;

const int MAX_N = 100;
const int MAX_K = 100;

int main(int argc, char **argv)
{
    int a[MAX_K];
    int n, k, t;

    while (true) {
        cin >> n >> k;
        if (n == 0) {
            break;
        }

        for (int i = 0; i < k; ++i) {
            cin >> t;
            a[i] = t;
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                cin >> t;
                a[j] -= t;
            }
        }

        bool canServe = true;
        for (int i = 0; i < k; ++i) {
            if (a[i] < 0) {
                canServe = false;
                break;
            }
        }

        cout << (canServe ? "Yes" : "No") << '\n';
    }

    return 0;
}
