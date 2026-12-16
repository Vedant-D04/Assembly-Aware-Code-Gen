#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int a = 0, b = 0, p = 0, g = 0;
    int n = s.size();
    
    for (int i = 0; i < n;) {
        // Unroll the loop by 4 iterations
        for (int j = 0; j < 4 && i + j < n; ++j) {
            char c = s[i + j];
            if (c == 'g') {
                if (p < g) {
                    ++p;
                    ++a;
                } else {
                    ++g;
                }
            } else if (c == 'p') {
                if (p < g) {
                    ++p;
                } else {
                    ++g;
                    ++b;
                }
            }
        }
        i += 4;
    }
    
    cout << a - b;
}
