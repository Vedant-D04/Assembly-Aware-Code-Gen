#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int a = 0, b = 0, p = 0, g = 0;
    
    for (char ch : s) {
        if (ch == 'g') {
            if (p < g) {
                p++;
                a++;
            } else {
                g++;
            }
        } else { // ch == 'p'
            if (p < g) {
                p++;
            } else {
                g++;
                b++;
            }
        }
    }
    
    cout << a - b;
    return 0;
}
