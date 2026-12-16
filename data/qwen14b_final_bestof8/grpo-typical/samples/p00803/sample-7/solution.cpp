#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<int> tetrahedral(97);
    for (int i = 1; i <= 96; ++i) {
        tetrahedral[i] = i * (i + 1) * (i + 2) / 6;
    }

    int a;
    while (cin >> a && a > 0) {
        int max_sum = 0;
        vector<int> cubic(97);
        for (int i = 0; i < 97; ++i) {
            cubic[i] = i * i * i;
            if (cubic[i] > a) break;
        }

        for (int i = 0; i < 97 && cubic[i] <= a; ++i) {
            int remaining = a - cubic[i];
            auto it = upper_bound(tetrahedral.begin(), tetrahedral.end(), remaining);
            int tetra = prev(it) - tetrahedral.begin();
            max_sum = max(max_sum, cubic[i] + tetrahedral[tetra]);
        }

        cout << max_sum << endl;
    }
    return 0;
}
