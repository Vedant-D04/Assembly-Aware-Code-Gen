#include <iostream>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;
    while (b != 0) {
        swap(a, b);
        b %= a;
    }
    cout << a << endl;
    return 0;
}
