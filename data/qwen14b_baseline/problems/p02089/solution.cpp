#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Q, L, R;
    cin >> N >> Q >> L >> R;
    
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    for (int i = 0; i < Q; ++i) {
        int q;
        long long x, s, t;
        cin >> q >> x >> s >> t;
        
        if (q == 1) {
            for (auto &a : A) {
                if (a >= x) {
                    a = t * (a + s);
                }
            }
        } else if (q == 2) {
            for (auto &a : A) {
                if (a <= x) {
                    a = (a - s) / t;
                }
            }
        }
    }
    
    int count = 0;
    for (const auto &a : A) {
        if (a >= L && a <= R) {
            ++count;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
