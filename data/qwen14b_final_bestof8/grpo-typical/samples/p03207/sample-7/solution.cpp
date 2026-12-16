#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);

    int n;
    cin >> n;
    int ans = 0;
    int num = INT_MIN;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (x > num) {
            num = x;
        }
        ans += x;
    }

    // Inline assembly to optimize division
    asm volatile (
        "shr $1, %%eax\n\t"  // Divide by 2 using shift right
        "sub %%eax, %%ebx\n\t" // Subtract the result from ans
        : "=b" (ans)
        : "a" (num), "b" (ans)
    );

    cout << ans << '\n';
    return 0;
}
