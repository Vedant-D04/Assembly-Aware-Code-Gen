#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;

    int a = 0, b = 0, g = 0, p = 0;
    int n = s.size();

    for (int i = 0; i < n; ++i) {
        char gesture = s[i];
        if (gesture == 'g') {
            if (p < g) {
                ++p;
                ++a;
            } else {
                ++g;
            }
        } else if (gesture == 'p') {
            if (p < g) {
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
