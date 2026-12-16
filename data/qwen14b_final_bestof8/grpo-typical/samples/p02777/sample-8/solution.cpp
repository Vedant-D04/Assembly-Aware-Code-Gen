#include <iostream>
using namespace std;

int main() {
    string S, T;
    int A, B;
    string U;
    cin >> S >> T;
    cin >> A >> B;
    cin >> U;

    if (U == S) {
        cout << A - 1 << " " << B << '\n';
    } else {
        cout << A << " " << B - 1 << '\n';
    }

    return 0;
}
