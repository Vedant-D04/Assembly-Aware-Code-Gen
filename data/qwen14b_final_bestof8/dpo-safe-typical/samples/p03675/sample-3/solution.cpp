#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<int> b;
    b.reserve(n); // Reserve space to avoid multiple allocations

    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        b.push_back(x);
    }

    reverse(b.begin(), b.end());

    for (int i = 0; i < n; ++i) {
        if (i > 0) printf(" ");
        printf("%d", b[i]);
    }
    printf("\n");

    return 0;
}
