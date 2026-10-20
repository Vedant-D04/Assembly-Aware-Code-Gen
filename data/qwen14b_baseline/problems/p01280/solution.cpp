#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    while (cin >> N && N != 0) {
        int maxVolume = 0;
        for (int i = 0; i < N; ++i) {
            int d, t;
            cin >> d >> t;
            vector<int> volumes(d);
            for (int j = 0; j < d; ++j) {
                cin >> volumes[j];
            }
            // Find the maximum volume in the cycle starting from time t
            int maxInCycle = *max_element(volumes.begin() + t, volumes.end());
            if (t > 0) {
                maxInCycle = max(maxInCycle, *max_element(volumes.begin(), volumes.begin() + t));
            }
            maxVolume = max(maxVolume, maxInCycle);
        }
        cout << maxVolume << endl;
    }
    return 0;
}
