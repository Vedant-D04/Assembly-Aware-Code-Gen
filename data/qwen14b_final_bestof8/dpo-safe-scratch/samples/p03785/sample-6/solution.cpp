#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    long long C, K;
    cin >> N >> C >> K;
    vector<long long> T(N);
    for(int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    sort(T.begin(), T.end());
    long long ans = 0;
    for(int i = 0; i < N;) {
        long long end_time = T[i] + K;
        int count = 0;
        while(i < N && T[i] <= end_time) {
            ++count;
            if(count == C) {
                break;
            }
            ++i;
        }
        ++ans;
    }
    cout << ans << endl;
    return 0;
}
