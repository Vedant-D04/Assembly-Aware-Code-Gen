#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;

    int a = 0, b = 0, p = 0, g = 0;
    int n = s.size();

    for (int i = 0; i < n; i += 4) {
        if (i + 0 < n) {
            char c = s[i];
            if (c == 'g') {
                if (p < g) p++, a++;
                else g++;
            } else if (c == 'p') {
                if (p < g) p++;
                else g++, b++;
            }
        }
        if (i + 1 < n) {
            char c = s[i + 1];
            if (c == 'g') {
                if (p < g) p++, a++;
                else g++;
            } else if (c == 'p') {
                if (p < g) p++;
                else g++, b++;
            }
        }
        if (i + 2 < n) {
            char c = s[i + 2];
            if (c == 'g') {
                if (p < g) p++, a++;
                else g++;
            } else if (c == 'p') {
                if (p < g) p++;
                else g++, b++;
            }
        }
        if (i + 3 < n) {
            char c = s[i + 3];
            if (c == 'g') {
                if (p < g) p++, a++;
                else g++;
            } else if (c == 'p') {
                if (p < g) p++;
                else g++, b++;
            }
        }
    }

    cout << a - b;
}
