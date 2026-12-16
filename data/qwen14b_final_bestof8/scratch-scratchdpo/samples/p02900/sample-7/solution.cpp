#include <cstdio>
int p[10001], pcnt;
bool np[10001];
int main() {
  for (int i = 2; i <= 10000; ++i) {
    if (!np[i]) p[pcnt++] = i;
    for (int j = 0; j < pcnt && i * p[j] <= 10000; ++j) {
      np[i * p[j]] = true;
      if (i % p[j] == 0) break;
    }
  }
  int n, m;
  scanf("%d%d", &n, &m);
  int ans = 0;
  for (int i = 0; i < pcnt && p[i] <= n && p[i] <= m; ++i)
    if (n % p[i] == 0 && m % p[i] == 0) ++ans;
  printf("%d\n", ans + 1);
}
