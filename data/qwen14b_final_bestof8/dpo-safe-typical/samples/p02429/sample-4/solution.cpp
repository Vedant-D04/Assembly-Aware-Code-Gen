#include <iostream>
#include <vector>

using namespace std;

int main() {
    long n, k, e;
    cin >> n >> k;
    
    vector<int> b(k);
    for(int i = 0; i < k; ++i) {
        cin >> b[i];
    }
    
    for(long i = 0; i < (1L << k); ++i) {
        int cnt = 0;
        vector<int> subset;
        
        for(int j = 0; j < k; ++j) {
            if(i & (1 << j)) {
                cnt |= (1 << b[j]);
                subset.push_back(b[j]);
            }
        }
        
        cout << cnt << ": ";
        for(size_t j = 0; j < subset.size(); ++j) {
            cout << subset[j];
            if(j < subset.size() - 1) cout << " ";
        }
        cout << endl;
    }
    
    return 0;
}
