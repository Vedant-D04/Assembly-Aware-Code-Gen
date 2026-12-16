#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    while (N--) {
        cin >> a >> b >> c;
        // Sort sides to simplify comparison
        if (a > b) swap(a, b);
        if (b > c) swap(b, c);
        if (a > b) swap(a, b);

        // Check Pythagorean theorem using bitwise operations
        bool isRightTriangle = false;
        __asm__ (
            "imul %%eax, %%eax\n\t"  // a^2
            "imul %%ebx, %%ebx\n\t"  // b^2
            "imul %%ecx, %%ecx\n\t"  // c^2
            "add %%eax, %%ebx\n\t"   // a^2 + b^2
            "cmp %%ecx, %%ebx\n\t"   // compare with c^2
            "sete %%dl\n\t"          // set dl if equal
            : "=d"(isRightTriangle)
            : "a"(a), "b"(b), "c"(c)
            : "cc"
        );

        if (isRightTriangle) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    }
    return 0;
}
