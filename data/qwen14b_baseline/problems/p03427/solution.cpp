#include <iostream>
#include <string>

using namespace std;

int main() {
    string N;
    cin >> N;
    
    int max_sum = 0;
    int n = N.size();
    
    // If N is a single digit number, the maximum sum is N itself
    if (n == 1) {
        max_sum = N[0] - '0';
    } else {
        // Calculate the sum of digits if N is composed of 9s
        max_sum = 9 * (n - 1);
        
        // Check the last digit of N
        int last_digit = N[n - 1] - '0';
        
        // If the last digit is less than 9, we can increase the sum by 1
        if (last_digit < 9) {
            max_sum += last_digit + 1;
        } else {
            // Otherwise, we need to check the second last digit
            if (n > 1) {
                int second_last_digit = N[n - 2] - '0';
                if (second_last_digit > 0) {
                    max_sum += 9;
                }
            }
        }
    }
    
    cout << max_sum << endl;
    
    return 0;
}
