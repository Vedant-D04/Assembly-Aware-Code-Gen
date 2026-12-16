#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    long long ans = 0;
    long long tmplength = 0;

    for (long long i = 0; i < s.size(); i++) {
        if (!(s[i] == 'A' || s[i] == 'C' || s[i] == 'G' || s[i] == 'T')) {
            asm volatile ("cmpl %%rcx, %%rdi\n\t"
                          "cmovl %%rcx, %%rdi\n\t"
                          : "=r" (ans)
                          : "r" (tmplength), "r" (ans)
                          : "cc");
            tmplength = 0;
        } else {
            tmplength++;
        }
    }

    asm volatile ("cmpl %%rcx, %%rdi\n\t"
                  "cmovl %%rcx, %%rdi\n\t"
                  : "=r" (ans)
                  : "r" (tmplength), "r" (ans)
                  : "cc");

    cout << ans << '\n';
    return 0;
}
