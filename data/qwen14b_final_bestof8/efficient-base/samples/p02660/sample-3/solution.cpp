#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    if (N == 1) {
        cout << "0\n";
        return 0;
    }

    int result = 0;
    long long factor = 2;

    while (N > 1) {
        if (N % factor == 0) {
            result++;
            do {
                N /= factor;
            } while (N % factor == 0);
        }
        factor++;
        if (factor * factor > N) {
            if (N > 1) {
                result++;
            }
            break;
        }
    }

    cout << result << "\n";
    return 0;
}
