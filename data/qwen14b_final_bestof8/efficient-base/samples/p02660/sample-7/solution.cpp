#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    int count = 0;
    long long z = 2;

    while (N > 1) {
        if (N % z == 0) {
            do {
                N /= z;
            } while (N % z == 0);
            count++;
        }
        z++;
        if (z * z > N) {
            if (N > 1) {
                count++;
            }
            break;
        }
    }

    cout << count << '\n';
    return 0;
}
