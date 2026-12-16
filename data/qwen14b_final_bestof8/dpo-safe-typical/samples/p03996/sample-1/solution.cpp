#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    int aa[100005];
    for (int i = 0; i < q; i++) {
        scanf("%d", &aa[i]);
        aa[i]--;
    }
    int b[100005] = {0};
    int d[100005];
    int e[100005];
    int c = 0;
    vector<int> v[100005];
    for (int i = q - 1; i >= 0; i -= 2) {
        int a = aa[i];
        if (b[a] == 0) {
            d[a] = c;
            e[c] = a;
            c++;
        }
        if (b[a] < n) {
            if (d[a] == 0 || b[a] < b[e[d[a] - 1]]) {
                v[b[a]].push_back(a);
                b[a]++;
            }
        }
        if (i > 0) {
            a = aa[i - 1];
            if (b[a] == 0) {
                d[a] = c;
                e[c] = a;
                c++;
            }
            if (b[a] < n) {
                if (d[a] == 0 || b[a] < b[e[d[a] - 1]]) {
                    v[b[a]].push_back(a);
                    b[a]++;
                }
            }
        }
    }
    bool f[100005] = {0};
    for (int x : v[0]) f[x] = true;
    for (int i = 0; i < m; i++) {
        if (!f[i]) v[0].push_back(i);
    }
    fill(f, f + m, false);
    for (int x : v[n - 1]) f[x] = true;
    for (int i = 0; i < m; i++) {
        if (!f[i]) v[n - 1].push_back(i);
    }
    if (v[0] == v[n - 1]) printf("Yes\n");
    else printf("No\n");
}
