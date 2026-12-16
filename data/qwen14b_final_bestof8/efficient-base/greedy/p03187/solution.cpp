#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L, N;
    cin >> L >> N;

    vector<ll> X(N);
    for(auto &x : X) cin >> x;

    // Add the starting point (0) and the end point (L) to the list of coordinates
    X.push_back(0);
    X.push_back(L);
    sort(X.begin(), X.end());

    ll max_distance = 0;
    for(int i = 0; i < N + 2; ++i){
        ll dist1 = X[i] - X[i - 1];
        ll dist2 = L - dist1;
        max_distance += max(dist1, dist2);
    }

    cout << max_distance << '\n';

    return 0;
}
