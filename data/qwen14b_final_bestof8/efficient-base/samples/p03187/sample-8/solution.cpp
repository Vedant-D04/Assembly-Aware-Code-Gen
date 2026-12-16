#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, N;
    cin >> L >> N;

    vector<long long> X(N);
    for(auto &x : X) cin >> x;

    // Sort the coordinates
    sort(X.begin(), X.end());

    // Calculate the distances
    long long max_distance = 0;
    long long prev = 0;

    for(int i = 0; i < N; ++i){
        max_distance = max(max_distance, min(X[i] - prev, L - X[i] + prev));
        prev = X[i];
    }

    // Check the last segment
    max_distance = max(max_distance, min(L - prev + X[0], prev - X[0]));

    cout << max_distance * 2 << '\n';

    return 0;
}
