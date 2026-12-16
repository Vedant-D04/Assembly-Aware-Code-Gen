#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length();
    
    // If the length of the string is even, Takahashi will win.
    // If the length of the string is odd, Aoki will win.
    if (n % 2 == 0) {
        cout << "First" << endl;
    } else {
        cout << "Second" << endl;
    }
    
    return 0;
}
