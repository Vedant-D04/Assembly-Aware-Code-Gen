#include <iostream>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    cout << a << endl;
    return 0;
}
