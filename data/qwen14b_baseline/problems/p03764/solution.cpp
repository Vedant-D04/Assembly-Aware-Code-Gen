#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<long long> x(n), y(m);
    for (int i = 0; i < n; ++i) {
        cin >> x[i];
    }
    for (int i = 0; i < m; ++i) {
        cin >> y[i];
    }
    
    long long total_area = 0;
    
    // Calculate the contribution of each pair of x lines
    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            long long width = x[j] - x[i];
            // Calculate the contribution of each pair of y lines
            for (int k = 0; k < m - 1; ++k) {
                for (int l = k + 1; l < m; ++l) {
                    long long height = y[l] - y[k];
                    total_area = (total_area + (width * height) % MOD) % MOD;
                }
            }
        }
    }
    
    cout << total_area << endl;
    
    return 0;
}
