#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    int count = 0;
    for (long long i = 2; i <= sqrt(N); ++i) {
        if (N % i == 0) {
            count++;
            while (N % (i * i) == 0) {
                N /= i * i;
            }
        }
    }
    if (N > 1) {
        count++;
    }

    cout << count << '\n';
    return 0;
}
