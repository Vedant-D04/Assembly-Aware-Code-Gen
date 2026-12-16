#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<long long> A(n), B(n);
    for(auto &x: A) cin >> x;
    for(auto &x: B) cin >> x;

    long long sumA = accumulate(A.begin(), A.end(), 0LL);
    long long sumB = accumulate(B.begin(), B.end(), 0LL);

    if(sumA < sumB) {
        cout << "-1\n";
        return 0;
    }

    // We need to increase some A[i] to meet B[i]
    vector<long long> diff(n);
    for(int i=0; i<n; i++) {
        diff[i] = max(0LL, B[i] - A[i]);
    }
    
    sort(diff.begin(), diff.end(), greater<long long>());
    
    // Try to use the largest diffs first
    long long remaining = sumA - sumB;
    int changes = 0;

    for(int i=0; i<n; i++) {
        if(diff[i] == 0) continue;
        if(diff[i] <= remaining) {
            remaining -= diff[i];
            changes++;
        } else {
            break;
        }
    }

    // If we can't use all diffs, then it's impossible
    if(remaining > 0) {
        cout << "-1\n";
    } else {
        cout << changes << "\n";
    }

    return 0;
}
