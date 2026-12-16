#include <iostream>
#include <iomanip>
using namespace std;

inline bool isRightTriangle(int a, int b, int c) {
    // Sort a, b, c such that a <= b <= c
    if (a > b) swap(a, b);
    if (a > c) swap(a, c);
    if (b > c) swap(b, c);

    // Check if a^2 + b^2 == c^2
    int aa = a * a;
    int bb = b * b;
    int cc = c * c;

    return (aa + bb == cc);
}

int main() {
    int N;
    cin >> N;
    while (N--) {
        int a, b, c;
        cin >> a >> b >> c;
        if (isRightTriangle(a, b, c)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
