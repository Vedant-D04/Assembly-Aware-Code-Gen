#include <cstdio>

int main() {
    int N, R;
    scanf("%d %d", &N, &R);

    int ans = R;
    if (N < 10) {
        // Inline assembly to reduce multiplication instructions
        asm (
            "mov %%rdx, %%rax;"
            "mov $10, %%rcx;"
            "sub %%rdi, %%rcx;"
            "imul $100, %%rcx;"
            "add %%rcx, %%rax;"
            : "=a"(ans)
            : "d"(R), "i"(N)
            : "rcx"
        );
    }
    printf("%d\n", ans);

    return 0;
}
