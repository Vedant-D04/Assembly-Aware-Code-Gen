#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string T, P;
    getline(cin, T);
    getline(cin, P);

    int n = T.size();
    int m = P.size();

    if (m > n) {
        return 0;
    }

    for (int i = 0; i <= n - m; ++i) {
        bool match = true;
        for (int j = 0; j < m; ++j) {
            if (T[i + j] != P[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            cout << i << '\n';
        }
    }

    return 0;
}
