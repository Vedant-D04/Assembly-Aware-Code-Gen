#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;

const int INF = 1001001001;
const int MAX_SIZE = 100000;

int main() {
    int N;
    cin >> N;
    vector<int> vec(N);
    vector<int> a(MAX_SIZE, 0);

    int maxi = 0;
    for (int i = 0; i < N; ++i) {
        cin >> vec[i];
        if (vec[i] > maxi) maxi = vec[i];
        a[vec[i]]++;
    }

    int ans = max(a[0], a[1]);
    for (int i = 1; i < maxi; ++i) {
        int cnt = a[i - 1] + a[i] + a[i + 1];
        if (ans < cnt) ans = cnt;
    }

    cout << ans << '\n';

    return 0;
}
