#include <iostream>
#include <cmath>

using namespace std;

int main() {
        long n;
        cin >> n;

        long double d_n = (long double)n;
        long double a = sqrt(n);
        long b = (long)a;
        long c;
        for (int i=b; i>=1; --i) {
                if (n%i==0) {
                        b = i;
                        c = n/b;
                        break;
                }
        }
        int b_digits, c_digits;
        b_digits = c_digits = 0;
        while (b>0) {
                b /= 10;
                b_digits++;
        }
        while (c>0) {
                c /= 10;
                c_digits++;
        }
        if (b_digits>c_digits) cout << b_digits << '\n';
        else cout << c_digits << '\n';
        return 0;
}
