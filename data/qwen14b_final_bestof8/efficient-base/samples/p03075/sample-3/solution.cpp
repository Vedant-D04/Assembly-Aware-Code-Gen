#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;

    if (b - a > k || c - b > k || d - c > k || e - d > k || e - a > k)
        cout << ":(";
    else
        cout << "Yay!";

    return 0;
}
