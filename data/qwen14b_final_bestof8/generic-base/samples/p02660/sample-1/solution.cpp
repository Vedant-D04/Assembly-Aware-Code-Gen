#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long N;
    cin >> N;
    if (N == 1) {
        cout << 0 << endl;
        return 0;
    }

    int ans = 0;
    for (long long i = 2; i * i <= N; ++i) {
        if (N % i == 0) {
            ++ans;
            while (N % i == 0) {
                N /= i;
            }
        }
    }
    if (N > 1) {
        ++ans;
    }
    cout << ans << endl;
    return 0;
}
