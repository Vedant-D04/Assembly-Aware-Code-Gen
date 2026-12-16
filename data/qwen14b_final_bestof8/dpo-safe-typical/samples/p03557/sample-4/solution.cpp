#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    multiset<int> A, B, C;
    for (int i = 0; i < n; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        A.insert(a);
        B.insert(b);
        C.insert(c);
    }

    long long ret = 0;
    for (auto it_b = B.begin(); it_b != B.end(); ++it_b) {
        int b = *it_b;
        auto it_a = A.upper_bound(b);
        auto it_c = C.lower_bound(b + 1);
        
        long long a_cnt = distance(A.begin(), it_a);
        long long c_cnt = distance(it_c, C.end());
        
        ret += a_cnt * c_cnt;
    }
    
    cout << ret << '\n';
    return 0;
}
