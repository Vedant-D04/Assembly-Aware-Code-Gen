#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<int> a(n);
    vector<int> b(n);

    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (i % 2 == 0) {
            a[i / 2] = x;
        } else {
            b[i / 2] = x;
        }
    }

    if (n % 2 == 0) {
        for (int i = n / 2 - 1; i >= 0; --i) {
            printf("%d ", b[i]);
        }
        for (int i = 0; i < n / 2; ++i) {
            printf("%d ", a[i]);
        }
    } else {
        for (int i = n / 2; i >= 0; --i) {
            printf("%d ", a[i]);
        }
        for (int i = 0; i < n / 2; ++i) {
            printf("%d ", b[i]);
        }
    }

    return 0;
}
