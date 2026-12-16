#include <iostream>
using namespace std;

int main() {
    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;
    cout << ((b-a > k || c-b > k || d-c > k || e-d > k) ? ":(" : "Yay!") << endl;
    return 0;
}
