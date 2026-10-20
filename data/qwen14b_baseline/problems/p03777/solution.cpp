#include <iostream>
using namespace std;

int main() {
    char a, b;
    cin >> a >> b;

    if (a == 'H') {
        // AtCoDeer is honest
        cout << b;
    } else {
        // AtCoDeer is dishonest
        if (b == 'H') {
            cout << 'D';
        } else {
            cout << 'H';
        }
    }

    return 0;
}
