#include <iostream>
#include <vector>

using namespace std;

int main() {
    int k, q;
    cin >> k >> q;
    
    vector<long long> d(k);
    for (int i = 0; i < k; ++i) {
        cin >> d[i];
    }
    
    while (q--) {
        long long n, x, m;
        cin >> n >> x >> m;
        
        long long count = 0;
        long long prev_mod = x % m;
        
        for (long long j = 1; j < n; ++j) {
            long long next_val = x + (j - 1) * d[(j - 1) % k];
            long long next_mod = next_val % m;
            
            if (prev_mod < next_mod) {
                count++;
            }
            
            prev_mod = next_mod;
        }
        
        cout << count << endl;
    }
    
    return 0;
}
