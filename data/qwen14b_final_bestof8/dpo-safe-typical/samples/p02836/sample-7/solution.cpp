#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    int hug = 0;
    int ssize = S.size();

    // Inline assembly to optimize the loop
    __asm__ volatile (
        "xor %%rcx, %%rcx\n\t"  // Initialize rcx to 0
        "xor %%rax, %%rax\n\t"  // Initialize rax to 0
        "1:\n\t"
        "cmp %%rcx, %%rax\n\t"  // Compare rcx with rax
        "jge 2f\n\t"           // If rcx >= rax, jump to end
        "movzb (%1, %%rcx), %%edx\n\t"  // Load byte from S[rcx]
        "movzb (%1, %%rdx), %%ebx\n\t"  // Load byte from S[ssize - 1 - rcx]
        "cmp %%edx, %%ebx\n\t"  // Compare S[rcx] and S[ssize - 1 - rcx]
        "jne 3f\n\t"           // If not equal, increment hug
        "inc %%rcx\n\t"        // Increment rcx
        "jmp 1b\n\t"           // Repeat loop
        "3:\n\t"
        "inc %%edi\n\t"        // Increment hug
        "inc %%rcx\n\t"        // Increment rcx
        "jmp 1b\n\t"           // Repeat loop
        "2:\n\t"
        : "=D"(hug), "=c"(ssize)
        : "0"(S.data()), "1"(&ssize), "d"(&hug)
        : "%rax", "%rbx", "%rcx", "%rdx"
    );

    std::cout << hug << '\n';

    return 0;
}
