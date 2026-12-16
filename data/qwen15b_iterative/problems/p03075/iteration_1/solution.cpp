#include <iostream>
#include <vector>

int main() {
    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;

    std::vector<int> distances(5);
    distances[0] = b - a;
    distances[1] = c - b;
    distances[2] = d - c;
    distances[3] = e - d;

    bool found = false;
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 5; ++j) {
            if (distances[i] > k || distances[j] > k) {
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
