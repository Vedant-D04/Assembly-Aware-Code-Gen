#include <iostream>
using namespace std;

int main() {
    int M, D;
    cin >> M >> D;

    int count = 0;
    for(int m = 1; m <= M; ++m) {
        for(int d = 10; d <= D; ++d) { // d must be a two-digit number
            int d10 = d / 10; // tens digit
            int d1 = d % 10;  // ones digit
            if(d1 >= 2 && d10 >= 2 && d1 * d10 == m) {
                ++count;
            }
        }
    }

    cout << count << endl;
    return 0;
}
