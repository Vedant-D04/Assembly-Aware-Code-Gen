#include <iostream>
#include <cmath>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N;
    cin >> N;

    if (N == 1) {
        cout << 0 << '\n';
        return 0;
    }

    int count = 0;
    for (ll i = 2; i <= sqrt(N); ++i) {
        if (N % i == 0) {
            count++;
            while (N % i == 0) {
                N /= i;
            }
        }
    }
    if (N > 1) {
        count++;
    }

    cout << count << '\n';
    return 0;
}
