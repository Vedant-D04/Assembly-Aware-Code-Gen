#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int a = 0, b = 0;
    int p = 0, g = 0;
    
    for(char c : s) {
        if(c == 'g') {
            if(p < g) {
                p++;
                a++;
            } else {
                g++;
            }
        } else { // c == 'p'
            if(p < g) {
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
