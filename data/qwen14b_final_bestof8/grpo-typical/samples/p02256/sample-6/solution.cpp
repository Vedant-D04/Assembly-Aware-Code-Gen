#include <iostream>
using namespace std;

int main() {
    int x, y; cin >> x >> y;
    if (x < y) swap(x, y);
    
    __asm__ (
        "1:\n\t"
        "xor %%edx, %%edx\n\t"
        "div %%esi\n\t"
        "mov %%esi, %%eax\n\t"
        "mov %%edx, %%esi\n\t"
        "test %%esi, %%esi\n\t"
        "jnz 1b\n\t"
        : "=a"(x)
        : "a"(x), "S"(y)
        : "edx"
    );

    cout << x << '\n';
    return 0;
}
