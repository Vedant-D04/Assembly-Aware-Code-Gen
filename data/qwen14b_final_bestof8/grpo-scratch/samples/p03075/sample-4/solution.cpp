#include <iostream>
using namespace std;

int main() {
    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;

    bool canCommunicate = true;

    // Check distances between all pairs of antennas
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
        cout << "Yay!" << endl;
    } else {
        cout << ":(" << endl;
    }

    return 0;
}
