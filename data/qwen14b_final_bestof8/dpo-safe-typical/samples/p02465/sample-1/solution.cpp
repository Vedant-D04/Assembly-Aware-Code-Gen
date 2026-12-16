#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

inline void read_vector(vector<ll>& vec, int n) {
    vec.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> vec[i];
    }
}

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n, m;
    cin >> n;
    vector<ll> a;
    read_vector(a, n);
    cin >> m;
    vector<ll> b;
    read_vector(b, m);
    vector<ll> res;
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(res));
    for (ll x : res) {
        cout << x << '\n';
    }

    return 0;
}
