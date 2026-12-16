#include <iostream>
using namespace std;

int main() {
    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;

    bool found = false;
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 5; ++j) {
            if (abs(d[i] - d[j]) > k) {
                found = true;
                break;
            }
        }
        if (found) break;
    }

    if (found) cout << ":" << endl;
    else cout << "Yay!" << endl;

    return 0;
}
