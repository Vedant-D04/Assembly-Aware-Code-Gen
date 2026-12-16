#include <iostream>
#include <vector>
using namespace std;

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    int N;
    while (cin >> N) {
        int count = 0;
        for (int i = 1; i <= N / 2; ++i) {
            if (isPrime(i) && isPrime(N - i + 1)) {
                ++count;
            }
        }
        cout << count << endl;
    }
    return 0;
}
