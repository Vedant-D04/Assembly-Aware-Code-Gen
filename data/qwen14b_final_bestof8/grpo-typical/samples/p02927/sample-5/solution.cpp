#include <iostream>
using namespace std;

int main() {
    int mm, dd;
    cin >> mm >> dd;
    int sum = 0;
    
    // Loop over possible values of d10 and d1
    for (int d10 = 2; d10 <= 9; ++d10) {
        for (int d1 = 2; d1 <= 9; ++d1) {
            int m = d1 * d10;
            if (m > mm) break; // No need to check further if m exceeds mm
            if (m >= 1 && m <= mm && d10 * 10 + d1 <= dd) {
                ++sum;
            }
        }
    }
    
    cout << sum << endl;
    return 0;
}
