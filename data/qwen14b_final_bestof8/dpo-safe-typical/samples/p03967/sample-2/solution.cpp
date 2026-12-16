#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int g = 0, p = 0, a = 0, b = 0;
    int n = s.size();
    
    for (int i = 0; i < n; i += 2) {
        if (i + 1 < n) {
            if (s[i] == 'g' && s[i + 1] == 'g') {
                if (p < g) p++, a++;
                else g++;
                if (p < g) p++, a++;
                else g++;
            } else if (s[i] == 'g' && s[i + 1] == 'p') {
                if (p < g) p++, a++;
                else g++;
                if (p < g) p++;
                else g++, b++;
            } else if (s[i] == 'p' && s[i + 1] == 'g') {
                if (p < g) p++;
                else g++, b++;
                if (p < g) p++, a++;
                else g++;
            } else { // s[i] == 'p' && s[i + 1] == 'p'
                if (p < g) p++;
                else g++, b++;
                if (p < g) p++;
                else g++, b++;
            }
        } else {
            if (s[i] == 'g') {
                if (p < g) p++, a++;
                else g++;
            } else { // s[i] == 'p'
                if (p < g) p++;
                else g++, b++;
            }
        }
    }
    
    cout << a - b;
    return 0;
}
