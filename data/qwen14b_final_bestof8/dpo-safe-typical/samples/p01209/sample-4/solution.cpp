#include <iostream>
#include <string>
#include <cmath>
using namespace std;

typedef unsigned long long ull;

int main() {
    int base;
    string a;
    while(cin >> base >> a, base) {
        ull m = 0;
        for(char c : a) {
            m *= base;
            m += c <= '9' ? c - '0' : c - 'A' + 10;
        }

        ull count = 0;
        for(ull i = 2; i <= m / i; ++i) {
            ull power = i;
            ull factor = 0;
            while(power <= m) {
                factor += m / power;
                power *= i;
            }
            if(factor == 0) continue;
            if(count == 0 || factor < count) count = factor;
        }
        // Check for prime numbers greater than sqrt(m)
        if(count == 0) {
            for(ull i = m / 2 + 1; i <= m; ++i) {
                bool isPrime = true;
                for(ull j = 2; j <= sqrt(i); ++j) {
                    if(i % j == 0) {
                        isPrime = false;
                        break;
                    }
                }
                if(isPrime) {
                    count = 1;
                    break;
                }
            }
        }
        cout << count << '\n';
    }
}
