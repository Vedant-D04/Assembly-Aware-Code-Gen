#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<int> r(m, 0);
    
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        for (int j = 0; j < k; ++j) {
            int food;
            cin >> food;
            --food;
            if (r[food] < n) {
                ++r[food];
            }
        }
    }
    
    int count = 0;
    for (int i = 0; i < m; ++i) {
        if (r[i] == n) {
            ++count;
        }
    }
    
    cout << count << '\n';
    return 0;
}
