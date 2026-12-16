#include <iostream>
#include <algorithm>
using namespace std;

static const int MAX = 200000;

int main() {
    int R[MAX], n;
    
    cin >> n;
    for (int i = 0; i < n; ++i) cin >> R[i];

    int maxv = -2000000000;
    int minimum = R[0];
    
    for (int i = 1; i < n; i += 2) {
        int r1 = R[i];
        int r2 = (i + 1 < n) ? R[i + 1] : 0;
        
        maxv = max(maxv, r1 - minimum);
        maxv = max(maxv, r2 - minimum);
        
        minimum = min(minimum, r1);
        minimum = min(minimum, r2);
    }

    cout << maxv << '\n';
    
    return 0;
}
