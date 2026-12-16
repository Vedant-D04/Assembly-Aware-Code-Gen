#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    for(int i = 0; i < N; ++i) {
        cin >> a >> b >> c;
        // Ensure a <= b <= c
        if (a > b) swap(a, b);
        if (a > c) swap(a, c);
        if (b > c) swap(b, c);

        // Check Pythagorean theorem
        if (a * a + b * b == c * c) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
