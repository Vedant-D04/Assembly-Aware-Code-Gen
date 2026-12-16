#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;
    
    // Iterate over possible tens digits (d10)
    for (int d10 = 2; d10 <= min(9, mm); ++d10) {
        // Calculate the required ones digit (d1)
        int d1 = mm / d10;
        
        // Check if d1 is valid and if d1 * d10 == mm
        if (d1 >= 2 && d1 * d10 == mm) {
            // Count the number of valid days (d) for this combination
            sum += min(dd, 10 * d10 + d1 - 1) - 10 * d10 + 1;
        }
    }
    
    printf("%d\n", sum);
    return 0;
}
