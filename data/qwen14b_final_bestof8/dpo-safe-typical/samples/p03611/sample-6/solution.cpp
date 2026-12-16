#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    int arr[MAXN];
    int freq[MAXN] = {0};
    int maxi = 0;
    
    for (int i = 0; i < N; ++i) {
        cin >> arr[i];
        if (arr[i] > maxi) maxi = arr[i];
        freq[arr[i]]++;
    }
    
    int ans = freq[0] + freq[1];
    for (int i = 1; i < maxi; ++i) {
        int cnt = freq[i-1] + freq[i] + freq[i+1];
        if (ans < cnt) ans = cnt;
    }
    
    cout << ans << '\n';
    return 0;
}
