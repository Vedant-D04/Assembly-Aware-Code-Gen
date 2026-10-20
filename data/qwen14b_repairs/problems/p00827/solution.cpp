#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int a, b, d;
    while (cin >> a >> b >> d) {
        if (a == 0 && b == 0 && d == 0) break;
        
        int min_weights = INT_MAX;
        int x = 0, y = 0;
        
        for (int i = 0; i * a <= d; ++i) {
            int remaining = d - i * a;
            if (remaining % b == 0) {
                int j = remaining / b;
                if (i + j < min_weights) {
                    min_weights = i + j;
                    x = i;
                    y = j;
                }
            }
        }
        
        cout << x << " " << y << endl;
    }
    
    return 0;
}
