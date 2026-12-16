#include <cstdio>
#include <vector>
#include <unordered_map>
#define maxn 100005
using namespace std;

long long a[maxn];
long long remainder[maxn];
int main() {
    long long n, m, answer = 0;
    scanf("%lld%lld", &n, &m);
    unordered_map<long long, long long> number_l;
    number_l[0] = 1; // Handle the case where the subarray starts from index 0
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &a[i]);
        remainder[i] = (remainder[i - 1] + a[i]) % m;
        answer += number_l[remainder[i]];
        number_l[remainder[i]]++;
    }
    printf("%lld\n", answer);
    return 0;
}
