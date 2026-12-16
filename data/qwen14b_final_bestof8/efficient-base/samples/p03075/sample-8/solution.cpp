#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;

    bool canCommunicate = true;

    if (b - a > k) canCommunicate = false;
    if (c - a > k) canCommunicate = false;
    if (d - a > k) canCommunicate = false;
    if (e - a > k) canCommunicate = false;
    if (c - b > k) canCommunicate = false;
    if (d - b > k) canCommunicate = false;
    if (e - b > k) canCommunicate = false;
    if (d - c > k) canCommunicate = false;
    if (e - c > k) canCommunicate = false;
    if (e - d > k) canCommunicate = false;

    if (canCommunicate) {
        cout << "Yay!" << '\n';
    } else {
        cout << ":(" << '\n';
    }

    return 0;
}
