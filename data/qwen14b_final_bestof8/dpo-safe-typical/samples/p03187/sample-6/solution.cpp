#include <iostream>
#include <algorithm>
using namespace std;

long long L, n, A[200005], S[200005];

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for(long long i = 0; i < n; ++i)
        cin >> A[i];
    
    sort(A, A+n);
    
    S[0] = 0;
    for(long long i = 0; i < n; ++i)
        S[i+1] = S[i] + A[i];
    
    long long max_dist = 0;
    
    for(long long i = 0; i < n; ++i) {
        long long left = S[i] - S[0];
        long long right = S[n] - S[i+1];
        
        max_dist = max(max_dist, 2*left + 2*right + L - A[i]);
        max_dist = max(max_dist, 2*right + 2*left + L - A[i]);
    }
    
    cout << max_dist << "\n";
    return 0;
}
