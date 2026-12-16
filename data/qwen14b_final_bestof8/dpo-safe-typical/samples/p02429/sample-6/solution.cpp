#include <iostream>
#include <vector>

using namespace std;

int main() {
    long n, k, e;
    cin >> n >> k;
    
    vector<int> b(k);
    for(int i = 0; i < k; ++i) {
        cin >> e;
        b[i] = e;
    }
    
    long totalSubsets = 1 << k;
    for(long i = 0; i < totalSubsets; ++i) {
        long subsetSum = 0;
        cout << i << ":";
        bool first = true;
        
        for(int j = 0; j < k; ++j) {
            if(i & (1 << j)) {
                if(first) {
                    cout << " " << b[j];
                    first = false;
                } else {
                    cout << " " << b[j];
                }
                subsetSum |= (1 << b[j]);
            }
        }
        
        cout << endl;
    }
    
    return 0;
}
