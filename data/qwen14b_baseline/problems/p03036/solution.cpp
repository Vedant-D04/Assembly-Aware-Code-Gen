#include <iostream>
using namespace std;

int main() {
    int r, D, x_2000;
    cin >> r >> D >> x_2000;

    for (int i = 2001; i <= 2010; ++i) {
        x_2000 = r * x_2000 - D;
        cout << x_2000 << endl;
    }

    return 0;
}
