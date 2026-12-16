#include <iostream>

int main() {
    int x, y;
    std::cin >> x >> y;

    // Ensure x >= y
    if (x < y) std::swap(x, y);

    // Inline assembly for optimized GCD calculation
    __asm__ volatile (
        "1:\n\t"
        "xor %%edx, %%edx\n\t"
        "div %%ebx\n\t"
        "mov %%ebx, %%eax\n\t"
        "mov %%edx, %%ebx\n\t"
        "test %%ebx, %%ebx\n\t"
        "jne 1b\n\t"
        : "=a" (x), "=b" (y)
        : "a" (x), "b" (y)
        : "cc", "edx"
    );

    std::cout << x << '\n';
    return 0;
}
