#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    for (int i = 0; i < N; ++i) {
        cin >> a >> b >> c;
        // Identify the largest side
        if (a > b && a > c) {
            if (a * a == b * b + c * c) cout << "YES\n";
            else cout << "NO\n";
        } else if (b > a && b > c) {
            if (b * b == a * a + c * c) cout << "YES\n";
            else cout << "NO\n";
        } else {
            if (c * c == a * a + b * b) cout << "YES\n";
            else cout << "NO\n";
        }
    }
    return 0;
}
