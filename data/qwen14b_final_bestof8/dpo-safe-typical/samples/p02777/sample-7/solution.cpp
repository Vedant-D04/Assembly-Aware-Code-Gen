#include <iostream>
using namespace std;

int main() {
    string S, T, U;
    int A, B;
    cin >> S >> T >> A >> B >> U;
    if (U == S) {
        cout << A - 1 << " " << B;
    } else {
        cout << A << " " << B - 1;
    }
    cout << endl;
    return 0;
}
