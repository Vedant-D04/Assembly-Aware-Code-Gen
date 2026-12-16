#include <bits/stdc++.h>
using namespace std;

int main() {
    string S, T, U;
    cin >> S >> T;
    int A, B;
    cin >> A >> B;
    cin >> U;

    if (U == S) {
        A--;
    } else if (U == T) {
        B--;
    }

    cout << A << " " << B << endl;
    return 0;
}
