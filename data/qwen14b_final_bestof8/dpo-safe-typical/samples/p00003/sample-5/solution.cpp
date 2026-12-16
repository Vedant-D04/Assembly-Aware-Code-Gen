#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    int i;
    for (i = 0; i < N; ++i) {
        int sa, sb, sc;
        cin >> a >> b >> c;
        
        // Square the inputs before reading them
        sa = a * a;
        sb = b * b;
        sc = c * c;
        
        // Check the Pythagorean theorem condition directly
        if ((sa + sb == sc) || (sa + sc == sb) || (sb + sc == sa)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
