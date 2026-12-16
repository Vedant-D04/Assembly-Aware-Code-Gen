#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

long long gcd(long long a, long long b) {
    while (b) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    long long A, B;
    cin >> A >> B;
    
    long long g = gcd(A, B);
    int result = 0;
    
    for (long long i = 1; i <= sqrt(g); ++i) {
        if (g % i == 0) {
            if (gcd(i, g / i) == 1) {
                result++;
            }
            if (i * i != g) {
                result++;
            }
        }
    }
    
    cout << result << endl;
    return 0;
}
