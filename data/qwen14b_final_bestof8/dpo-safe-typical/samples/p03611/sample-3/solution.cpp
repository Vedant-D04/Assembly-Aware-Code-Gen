#include <bits/stdc++.h>
using namespace std;

const int INF = 1001001001;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> vec(N);
    vector<int> a(100000, 0);

    for (int i = 0; i < N;) {
        cin >> vec[i];
        a[vec[i]]++;
        i++;
        if (i < N) {
            cin >> vec[i];
            a[vec[i]]++;
            i++;
            if (i < N) {
                cin >> vec[i];
                a[vec[i]]++;
                i++;
            }
        }
    }

    int maxi = *max_element(vec.begin(), vec.end());
    int ans = a[0] + a[1];
    for (int i = 1; i < maxi; ++i) {
        int cnt = a[i-1] + a[i] + a[i+1];
        if (ans < cnt) {
            ans = cnt;
        }
    }

    cout << ans << '\n';
    return 0;
}
