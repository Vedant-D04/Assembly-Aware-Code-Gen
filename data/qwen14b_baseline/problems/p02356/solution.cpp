#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Q;
    cin >> N >> Q;
    
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    vector<long long> prefix_sum(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        prefix_sum[i] = prefix_sum[i - 1] + a[i - 1];
    }
    
    vector<long long> queries(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> queries[i];
    }
    
    for (long long x : queries) {
        int count = 0;
        for (int l = 1; l <= N; ++l) {
            int r = lower_bound(prefix_sum.begin() + l, prefix_sum.end(), prefix_sum[l - 1] + x + 1) - prefix_sum.begin();
            if (r > l) {
                count += r - l;
            }
        }
        cout << count << endl;
    }
    
    return 0;
}
