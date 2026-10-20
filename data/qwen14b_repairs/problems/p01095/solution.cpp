#include <numeric>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int m, n;
    while (cin >> m >> n) {
        if (m == 0 && n == 0) break;
        
        // Calculate the first dull year
        int dull_year = m * n;
        for (int i = m; i <= n; ++i) {
            dull_year = lcm(dull_year, i);
        }
        
        cout << dull_year - m << endl;
    }
    return 0;
}
