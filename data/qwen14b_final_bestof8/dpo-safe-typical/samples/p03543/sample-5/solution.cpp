#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    // Extract digits
    int d3 = n % 10;
    int d2 = (n / 10) % 10;
    int d1 = (n / 100) % 10;
    int d0 = n / 1000;

    // Check for three or more consecutive same digits
    if ((d0 == d1 && d1 == d2) || (d1 == d2 && d2 == d3)) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }

    return 0;
}
