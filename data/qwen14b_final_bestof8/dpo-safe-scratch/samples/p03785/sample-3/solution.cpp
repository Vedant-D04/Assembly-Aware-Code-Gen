#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, C, K;
    cin >> N >> C >> K;
    vector<int> T(N);
    for(int i = 0; i < N; i++) {
        cin >> T[i];
    }
    sort(T.begin(), T.end());
    double start = T[0], end = T[0] + K;
    int count = 0;
    for(int i = 0; i < N; i++) {
        if(T[i] > end) {
            count++;
            start = T[i];
            end = start + K;
        }
    }
    cout << count + 1 << endl;
    return 0;
}
