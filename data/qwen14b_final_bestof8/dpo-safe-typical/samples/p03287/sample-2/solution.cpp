#include <cstdio>
#include <unordered_map>

#define maxn 100005

using namespace std;

long long a[maxn];
long long remainder[maxn];
unordered_map<long long, long long> number_l;

int main() {
    long long n, m, answer = 0;
    scanf("%lld%lld", &n, &m);

    for(long long i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
        remainder[i] = (remainder[i - 1] + a[i]) % m;
        answer += number_l[remainder[i]];
        number_l[remainder[i]]++;
    }

    answer += number_l[0];

    printf("%lld\n", answer);
    return 0;
}
