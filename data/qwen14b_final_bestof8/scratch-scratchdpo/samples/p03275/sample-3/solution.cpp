#include <cstdio>
#include <algorithm>
#include <vector>

const int maxn = 1e5 + 10;

int n;
int a[maxn];
std::vector<int> v;

void add(int x) {
    int p = std::lower_bound(v.begin(), v.end(), x) - v.begin();
    if(p == v.size()) v.push_back(x);
    else v[p] = x;
}

int main() {
    scanf("%d", &n);
    for(int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
    }
    
    for(int i = 1; i <= n; i++) {
        std::vector<int> vtmp;
        for(int j = i; j <= n; j++) {
            vtmp.push_back(a[j]);
            std::sort(vtmp.begin(), vtmp.end());
            add(vtmp[vtmp.size()/2]);
        }
    }
    
    std::sort(v.begin(), v.end());
    printf("%d\n", v[v.size()/2]);
    return 0;
}
