#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        
        // Find lower bound
        auto lb = lower_bound(a.begin(), a.end(), k);
        int lower_bound_index = lb - a.begin();
        
        // Find upper bound
        auto ub = upper_bound(a.begin(), a.end(), k);
        int upper_bound_index = ub - a.begin();
        
        cout << lower_bound_index << " " << upper_bound_index << endl;
    }

    return 0;
}
