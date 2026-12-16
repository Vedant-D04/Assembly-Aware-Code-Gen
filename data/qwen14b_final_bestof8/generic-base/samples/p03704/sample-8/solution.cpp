#include <iostream>
#include <string>

using namespace std;

int rev(int n) {
    int r = 0;
    while (n > 0) {
        r = r * 10 + n % 10;
        n /= 10;
    }
    return r;
}

int main() {
    int D;
    cin >> D;
    int count = 0;
    for (int N = 1; N <= 1000000000; ++N) {
        if (rev(N) == N + D) {
            count++;
        }
    }
    cout << count << endl;
    return 0;
}
