#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    int digits[4];
    for (int i = 0; i < 4; ++i) {
        digits[i] = N % 10;
        N /= 10;
    }
    
    if (digits[0] == digits[1] && digits[1] == digits[2]) {
        cout << "Yes\n";
    } else if (digits[1] == digits[2] && digits[2] == digits[3]) {
        cout << "Yes\n";
    } else if (digits[0] == digits[1] && digits[1] == digits[2] && digits[2] == digits[3]) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    
    return 0;
}
