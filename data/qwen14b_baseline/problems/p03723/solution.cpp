#include <iostream>
using namespace std;

int main() {
    long long A, B, C;
    cin >> A >> B >> C;

    int count = 0;
    while (true) {
        // Check if any of them has an odd number of cookies
        if (A % 2 == 1 || B % 2 == 1 || C % 2 == 1) {
            break;
        }
        // Perform the action
        long long newA = B / 2 + C / 2;
        long long newB = A / 2 + C / 2;
        long long newC = A / 2 + B / 2;
        A = newA;
        B = newB;
        C = newC;
        count++;
        // Check for overflow
        if (A > 1e9 || B > 1e9 || C > 1e9) {
            cout << -1 << endl;
            return 0;
        }
    }

    cout << count << endl;
    return 0;
}
