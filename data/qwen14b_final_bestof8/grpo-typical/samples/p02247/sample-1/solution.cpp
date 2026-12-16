#include <iostream>
#include <string>

using namespace std;

int main(){
    string T, P;
    cin >> T >> P;
    int n = T.size(), m = P.size();
    if (m > n) return 0;

    for (int i = 0; i <= n - m; ++i) {
        bool isMatch = true;
        for (int j = 0; j < m; j += 2) { // Unrolling the inner loop
            if (T[i + j] != P[j]) {
                isMatch = false;
                break;
            }
            if (j + 1 < m && T[i + j + 1] != P[j + 1]) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) cout << i << '\n';
    }
}
