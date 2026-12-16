#include <iostream>
using namespace std;

int main() {
    int a, b; cin >> a >> b;
    asm (
        "cmp %%ebx, %%eax\n\t"
        "cmovg %%eax, %%ebx\n\t"
        "cmovl %%ebx, %%eax\n\t"
        "1:\n\t"
        "xor %%ecx, %%ecx\n\t"
        "idiv %%ebx\n\t"
        "mov %%ebx, %%eax\n\t"
        "mov %%edx, %%ebx\n\t"
        "test %%ebx, %%ebx\n\t"
        "jnz 1b\n\t"
        : "=a"(a)
        : "a"(a), "b"(b)
        : "ecx"
    );
    cout << a << '\n';
    return 0;
}
