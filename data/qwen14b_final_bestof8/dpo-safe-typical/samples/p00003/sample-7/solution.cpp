#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    for (int i = 0; i < N; ++i) {
        cin >> a >> b >> c;
        // Compute the squares directly in the comparison
        if ((a * a + b * b == c * c) || (a * a + c * c == b * b) || (b * b + c * c == a * a)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
