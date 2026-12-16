#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    // Extract digits
    int hundreds = n / 100;
    int units = n % 10;
    
    // Check if the number is a palindrome
    if (hundreds == units) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }
    
    return 0;
}
