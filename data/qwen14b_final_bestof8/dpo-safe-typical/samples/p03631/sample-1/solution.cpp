#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    // Extract the first and last digits
    int first_digit = n / 100;
    int last_digit = n % 10;
    
    // Compare the first and last digits
    if (first_digit == last_digit) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }
    
    return 0;
}
