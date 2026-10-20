#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

int main() {
    int a, b, c;
    while (cin >> a >> b >> c) {
        if (a == 0 && b == 0 && c == 0) break;
        
        bool found = false;
        for (int p = 1; p <= a; ++p) {
            if (a % p == 0) {
                int r = a / p;
                for (int q = -10000; q <= 10000; ++q) {
                    for (int s = -10000; s <= 10000; ++s) {
                        if (p * r * q + p * r * s == b && p * q * s == c) {
                            if (p > r || (p == r && q >= s)) {
                                cout << p << " " << q << " " << r << " " << s << endl;
                                found = true;
                                goto next_case;
                            }
                        }
                    }
                }
            }
        }
        if (!found) {
            cout << "Impossible" << endl;
        }
next_case:;
    }
    return 0;
}
