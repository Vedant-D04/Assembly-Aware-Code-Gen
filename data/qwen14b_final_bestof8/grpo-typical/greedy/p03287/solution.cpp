#include <stdio.h>

#define maxn 100005
using namespace std;

long long remainder[maxn];
long long a[maxn];
long long number_l[maxn];

int main() {
    long long n, m, answer = 0;
    scanf("%lld%lld", &n, &m);
    
    // Initialize the frequency array
    for (int i = 0; i < m; ++i) {
        number_l[i] = 0;
    }
    
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &a[i]);
        remainder[i] = (remainder[i - 1] + a[i]) % m;
        answer += number_l[remainder[i]];
        number_l[remainder[i]]++;
    }
    
    answer += number_l[0]; // Pairs starting from index 0
    
    printf("%lld\n", answer);
    return 0;
}
