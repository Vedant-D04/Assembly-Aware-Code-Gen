#include <bits/stdc++.h>
using namespace std;
const int INF = 1001001001;

int main() {
    int N;
    cin >> N;
    vector<int> vec(N), a(100000);
    int maxi = 0;
    for (int i = 0; i < N; ++i) {
        cin >> vec[i];
        if (vec[i] > maxi) maxi = vec[i];
        a[vec[i]]++;
    }

    int ans = a[0] + a[1];
    for (int i = 1; i < maxi; ++i) {
        ans = max(ans, a[i - 1] + a[i] + a[i + 1]);
    }

    cout << ans << '\n';
    return 0;
}
