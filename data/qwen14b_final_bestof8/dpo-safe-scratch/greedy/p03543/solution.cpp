#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    // Convert the number to a string to easily access each digit
    string numStr = to_string(N);
    
    // Check for three or more consecutive same digits
    if (numStr[0] == numStr[1] && numStr[1] == numStr[2]) {
        cout << "Yes" << endl;
    } else if (numStr[1] == numStr[2] && numStr[2] == numStr[3]) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
