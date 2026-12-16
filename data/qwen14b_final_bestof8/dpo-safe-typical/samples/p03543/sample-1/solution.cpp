#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    // Check for three consecutive identical digits
    if ((n / 100 == n / 1000) && (n / 10 == n / 1000)) {
        cout << "Yes" << '\n';
    } else if ((n % 1000 == n % 100) && (n % 100 == n % 10)) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }

    return 0;
}
