#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const double EPS = 1e-9;
typedef vector<int> vint;
typedef pair<int, int> pint;

inline void chmax(int& a, int b) { a = max(a, b); }

int main(int argc, char* argv[]) {
    int n;
    cin >> n;
    int v[20], c[20];

    for (int i = 0; i < n; ++i) {
        cin >> v[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
    }

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (v[i] > c[i]) {
            ans += v[i] - c[i];
        }
    }

    cout << ans << '\n';
    return 0;
}
