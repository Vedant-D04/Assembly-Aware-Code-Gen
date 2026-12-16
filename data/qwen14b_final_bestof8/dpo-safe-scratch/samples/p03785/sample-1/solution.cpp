#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, C, K;
    cin >> N >> C >> K;

    vector<int> T(N);
    for(int i = 0; i < N; ++i) {
        cin >> T[i];
    }

    sort(T.begin(), T.end());

    double buses = 0;
    for(int i = 0; i < N; i += C) {
        buses += 1.0;
        int last = min(i + C, N);
        double maxTime = T[last - 1] + K;
        while(last < N && T[last] <= maxTime) {
            ++last;
        }
        i = last - 1;
    }

    cout << static_cast<int>(buses) << endl;

    return 0;
}
