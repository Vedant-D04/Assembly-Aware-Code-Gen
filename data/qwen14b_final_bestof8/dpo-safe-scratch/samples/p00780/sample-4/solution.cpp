#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool isPrime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i <= sqrt(num); i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

int countGoldbachPairs(int n) {
    int count = 0;
    for (int i = 2; i <= n / 2; ++i) {
        if (isPrime(i) && isPrime(n - i)) {
            ++count;
        }
    }
    return count;
}

int main() {
    int n;
    while (cin >> n) {
        if (n == 0) break;
        cout << countGoldbachPairs(n) << endl;
    }
    return 0;
}
