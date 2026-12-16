#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    // Extract digits
    int d1 = n / 1000;
    int d2 = (n / 100) % 10;
    int d3 = (n / 10) % 10;
    int d4 = n % 10;

    // Check for three or more consecutive identical digits
    if ((d1 == d2 && d2 == d3) || (d2 == d3 && d3 == d4)) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }

    return 0;
}
