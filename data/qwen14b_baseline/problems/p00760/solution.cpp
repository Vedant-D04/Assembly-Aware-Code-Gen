#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<int> results(n);
    
    for (int i = 0; i < n; ++i) {
        int Y, M, D;
        cin >> Y >> M >> D;
        
        int days = 0;
        
        // Calculate days from year 1 to year Y-1
        for (int y = 1; y < Y; ++y) {
            if (y % 3 == 0) {
                days += 10 * 20;
            } else {
                days += 5 * 20 + 5 * 19;
            }
        }
        
        // Calculate days from month 1 to month M-1 in year Y
        if (Y % 3 == 0) {
            days += (M - 1) * 20;
        } else {
            days += (M / 2) * 20 + ((M + 1) / 2) * 19;
        }
        
        // Add days from day 1 to day D in month M
        if (M % 2 == 1 || (M % 2 == 0 && Y % 3 == 0)) {
            days += D;
        } else {
            days += D;
        }
        
        // Subtract the birthdate day itself
        --days;
        
        results[i] = days;
    }
    
    for (int result : results) {
        cout << result << endl;
    }
    
    return 0;
}
