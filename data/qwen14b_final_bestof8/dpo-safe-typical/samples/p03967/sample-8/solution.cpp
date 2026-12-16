#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int n = s.size();
    int a = 0, b = 0;
    int g = 0, p = 0;
    
    for (int i = 0; i < n; ++i) {
        char ch = s[i];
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
}
