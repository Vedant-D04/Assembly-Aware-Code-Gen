#include <iostream>
using namespace std;
typedef long long ll;

int main() {
    string s;
    cin >> s;
    
    ll a = 0, b = 0;
    ll g = 0, p = 0;
    
    for(char c : s) {
        if(c == 'g') {
            if(p < g) {
                p++; a++;
            } else {
                g++;
            }
        } else { // c == 'p'
            if(p < g) {
                p++;
            } else {
                g++; b++;
            }
        }
    }
    
    cout << a - b;
    return 0;
}
