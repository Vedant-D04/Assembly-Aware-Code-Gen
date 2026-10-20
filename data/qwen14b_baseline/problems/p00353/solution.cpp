#include <iostream>
using namespace std;

int main() {
    int m, f, b;
    cin >> m >> f >> b;

    if (m + f >= b) {
        cout << max(0, b - m) << endl;
    } else {
        cout << "NA" << endl;
    }

    return 0;
}
