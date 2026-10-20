#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Function to count the number of different triangles with prime sides that sum up to T
int countTriangles(int T) {
    int count = 0;
    for (int a = 2; a <= T / 3; ++a) {
        if (!isPrime(a)) continue;
        for (int b = a; b <= (T - a) / 2; ++b) {
            if (!isPrime(b)) continue;
            int c = T - a - b;
            if (c >= b && isPrime(c)) {
                ++count;
            }
        }
    }
    return count;
}

int main() {
    int T;
    while (cin >> T) {
        if (T == 0) break;
        cout << countTriangles(T) << endl;
    }
    return 0;
}
