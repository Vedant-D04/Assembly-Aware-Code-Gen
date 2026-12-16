#include <cstdio>
#include <vector>

using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        b[n - 1 - i] = x;
    }

    for (int x : b) {
        printf("%d ", x);
    }
    printf("\n");

    return 0;
}
