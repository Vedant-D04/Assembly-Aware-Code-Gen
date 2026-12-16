#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    X.push_back(0); // Add Takahashi's residence at coordinate 0
    X.push_back(L); // Add the end of the lake at coordinate L
    sort(X.begin(), X.end());
    
    long long max_distance = 0;
    for(int i = 0; i < N + 2; ++i) {
        long long d1 = (X[i] - X[i-1] + L) % L;
        long long d2 = (X[(i+1) % (N+2)] - X[i] + L) % L;
        max_distance = max(max_distance, max(d1, d2));
    }
    
    cout << max_distance * N << endl;
    return 0;
}
