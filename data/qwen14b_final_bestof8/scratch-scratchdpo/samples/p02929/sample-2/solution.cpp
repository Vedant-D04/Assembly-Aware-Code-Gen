#include <cstdio>
#include <cstring>

using namespace std;

const int MOD = 1000000007;

int n;
char s[100005];

int main() {
    scanf("%d %s", &n, s);
    
    if (n == 1) {
        if (s[0] == 'B') printf("1\n");
        else printf("0\n");
        return 0;
    }
    
    int cnt = 0;
    for (int i = 0; i < 2*n; i++) {
        if (s[i] == 'B') cnt++;
    }
    
    if (cnt % 2 != 0) {
        printf("0\n");
        return 0;
    }
    
    int half = cnt / 2;
    
    long long ans = 1;
    for (int i = 1; i <= half; i++) {
        ans = ans * i % MOD;
    }
    for (int i = 1; i <= half; i++) {
        ans = ans * i % MOD;
    }
    
    printf("%lld\n", ans);
    
    return 0;
}
