#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    for (int i = 0; i < N; i++) {
        cin >> a >> b >> c;
        
        // Sort a, b, c so that a <= b <= c
        if (a > b) swap(a, b);
        if (a > c) swap(a, c);
        if (b > c) swap(b, c);

        // Check if a, b, c form a valid triangle
        if (a + b <= c) {
            cout << "NO\n";
            continue;
        }

        // Check if it's a right triangle
        if (a * a + b * b == c * c) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
