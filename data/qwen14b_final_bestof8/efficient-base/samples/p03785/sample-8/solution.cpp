#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long C, K;
    cin >> N >> C >> K;

    vector<long long> T(N);
    for(int i = 0; i < N; ++i){
        cin >> T[i];
    }

    // Sort the arrival times
    sort(T.begin(), T.end());

    int buses = 0;
    for(int i = 0; i < N;){
        int j = i + C;
        // Find the maximum arrival time within the window [T[i], T[i] + K]
        while(j < N && T[j] <= T[i] + K){
            ++j;
        }
        // Assign all passengers from T[i] to T[j-1] to the current bus
        i = j;
        ++buses;
    }

    cout << buses << '\n';

    return 0;
}
