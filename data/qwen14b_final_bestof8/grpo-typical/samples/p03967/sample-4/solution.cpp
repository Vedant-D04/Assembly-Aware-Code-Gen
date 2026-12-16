#include <iostream>
using namespace std;

inline void processRock(int& p, int& g, int& a, int& b) {
    if (p < g) {
        ++p;
        ++a;
    } else {
        ++g;
    }
}

inline void processPaper(int& p, int& g, int& a, int& b) {
    if (p < g) {
        ++p;
    } else {
        ++g;
        ++b;
    }
}

int main() {
    string s;
    cin >> s;

    int p = 0, g = 0, a = 0, b = 0;

    for (char c : s) {
        if (c == 'g') {
            processRock(p, g, a, b);
        } else {
            processPaper(p, g, a, b);
        }
    }

    cout << (a - b);
    return 0;
}
