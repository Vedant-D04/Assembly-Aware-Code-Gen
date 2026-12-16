#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int a = 0, b = 0, p = 0, g = 0;
    size_t n = s.size();
    
    for(size_t i = 0; i < n; ++i) {
        if(s[i] == 'g') {
            if(p < g) {
                ++p;
                ++a;
            } else {
                ++g;
            }
        } else { // s[i] == 'p'
            if(p < g) {
                ++p;
            } else {
                ++g;
                ++b;
            }
        }
    }
    
    cout << a - b;
    return 0;
}
