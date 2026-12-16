#include<bits/stdc++.h>
using namespace std;

// Binary search to find the first element not less than val
long long lower_bound(vector<int>& vec, int val) {
    long long left = 0, right = vec.size();
    while (left < right) {
        long long mid = (left + right) / 2;
        if (vec[mid] < val) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

// Binary search to find the first element greater than val
long long upper_bound(vector<int>& vec, int val) {
    long long left = 0, right = vec.size();
    while (left < right) {
        long long mid = (left + right) / 2;
        if (vec[mid] <= val) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

int main() {
    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    long long ret = 0;
    
    for (int i = 0; i < n; ++i) cin >> A[i];
    for (int i = 0; i < n; ++i) cin >> B[i];
    for (int i = 0; i < n; ++i) cin >> C[i];
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    for (int i = 0; i < n; ++i) {
        long long a_cnt = lower_bound(A, B[i]);
        long long b_cnt = C.size() - upper_bound(C, B[i]);
        ret += a_cnt * b_cnt;
    }
    
    cout << ret << '\n';
    return 0;
}
