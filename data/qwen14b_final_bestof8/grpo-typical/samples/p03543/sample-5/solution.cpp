#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int thousands = n / 1000;
    int hundreds = (n / 100) % 10;
    int tens = (n / 10) % 10;
    int units = n % 10;

    if (thousands == hundreds && hundreds == tens ||
        hundreds == tens && tens == units) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
