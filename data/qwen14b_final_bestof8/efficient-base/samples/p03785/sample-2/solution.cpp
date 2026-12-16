#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, C, K;
    cin >> N >> C >> K;
    
    vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    
    sort(T.begin(), T.end());
    
    double buses = 0;
    for (int i = 0; i < N; ) {
        int start = i;
        int end = lower_bound(T.begin() + i, T.end(), T[i] + K) - T.begin();
        while (end - start > C) {
            end = lower_bound(T.begin() + start, T.end(), T[start] + K) - T.begin();
            start += C;
        }
        buses++;
        i = end;
    }
    
    cout << static_cast<int>(buses) << '\n';
    return 0;
}
