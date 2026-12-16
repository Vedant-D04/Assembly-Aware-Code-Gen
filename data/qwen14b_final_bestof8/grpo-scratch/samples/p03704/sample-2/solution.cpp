#include <iostream>
#include <vector>

using namespace std;

int rev(int n) {
    int reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return reversed;
}

int main() {
    long long D;
    cin >> D;

    int count = 0;
    for (long long N = 1; N <= 1e9 - D; ++N) {
        if (rev(N) == N + D) {
            count++;
        }
    }

    cout << count << endl;

    return 0;
}
