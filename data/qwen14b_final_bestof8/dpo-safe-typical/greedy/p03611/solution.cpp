#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;

const int MAXN = 100000;

int main() {
    int N;
    cin >> N;
    int a[MAXN] = {0};
    int maxi = 0;
    
    for (int i = 0; i < N; ++i) {
        int val;
        cin >> val;
        if (val > maxi) maxi = val;
        a[val]++;
    }
    
    int ans = max(a[0], a[1]);
    for (int i = 1; i < maxi; ++i) {
        int cnt = a[i-1] + a[i] + a[i+1];
        if (ans < cnt) ans = cnt;
    }
    
    cout << ans << '\n';
    
    return 0;
}
