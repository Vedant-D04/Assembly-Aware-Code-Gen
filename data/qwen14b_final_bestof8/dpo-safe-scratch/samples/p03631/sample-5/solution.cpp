#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    int original = N;
    int reversed = 0;
    
    while (N > 0) {
        int digit = N % 10;
        reversed = reversed * 10 + digit;
        N /= 10;
    }
    
    if (original == reversed) {
        cout << "Yes";
    } else {
        cout << "No";
    }
    
    return 0;
}
