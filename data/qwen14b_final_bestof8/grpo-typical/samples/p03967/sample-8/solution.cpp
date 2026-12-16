#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int a = 0, b = 0, p = 0, g = 0;
    
    for (char ch : s) {
        if (ch == 'g') {
            int new_p = (p < g) ? p + 1 : p;
            int new_a = (p < g) ? a + 1 : a;
            p = new_p;
            a = new_a;
            g++;
        } else if (ch == 'p') {
            int new_p = (p < g) ? p + 1 : p;
            int new_b = (p >= g) ? b + 1 : b;
            p = new_p;
            b = new_b;
            g++;
        }
    }
    
    cout << a - b;
}
