#include <bits/stdc++.h>
using namespace std;

int n, a[14], ans[52], c;
bool visited[200000];

int cal() {
  int res = 0;
  for (int i = 1; i < 13; ++i) res = res * 5 + a[i];
  return res;
}

bool dfs(int sum, int depth) {
  if (depth == n) return true;
  int state = cal();
  if (visited[state]) return false;
  visited[state] = true;
  for (int i = 13; i > 0; --i) {
    if (a[i] && sum % i == 0) {
      ans[depth] = i;
      a[i]--;
      if (dfs(sum - i, depth + 1)) return true;
      a[i]++;
    }
  }
  return false;
}

int main() {
  while (cin >> n && n) {
    memset(a, 0, sizeof(a));
    memset(visited, 0, sizeof(visited));
    c = 0;
    for (int i = 0, b; i < n; ++i) {
      scanf("%d", &b);
      a[b]++;
      c += b;
    }
    if (dfs(c, 0)) {
      for (int i = n - 1; i >= 0; --i) {
        if (i != n - 1) printf(" ");
        printf("%d", ans[i]);
      }
    } else printf("No");
    printf("\n");
  }
  return 0;
}
