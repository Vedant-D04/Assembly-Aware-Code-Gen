#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;
    cin >> a >> b;

    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }

    cout << a << '\n';

    return 0;
}
