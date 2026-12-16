#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    vector<int> cubics;
    vector<int> tetrahedrals;
    
    // Generate all cubic numbers up to 151200
    for(int i = 0; i * i * i <= 151200; ++i) {
        cubics.push_back(i * i * i);
    }
    
    // Generate all tetrahedral numbers up to 151200
    for(int i = 0; (i * (i + 1) * (i + 2)) / 6 <= 151200; ++i) {
        tetrahedrals.push_back((i * (i + 1) * (i + 2)) / 6);
    }
    
    int n;
    while(cin >> n && n > 0) {
        int result = 0;
        
        // Find the maximum sum of a cubic and a tetrahedral number <= n
        for(auto &c : cubics) {
            if(c > n) break;
            auto it = lower_bound(tetrahedrals.begin(), tetrahedrals.end(), n - c);
            if(it != tetrahedrals.end() && *it <= n - c) {
                result = max(result, c + *it);
            }
        }
        
        cout << result << endl;
    }
    
    return 0;
}
